/* Linked into base_movement.nro through the mobile medicine translation
 * unit. The original item bar, consumption dispatcher and dose tables stay
 * shared. All skeleton tracks are submitted in movement.c, exactly once. */
#include "item_link.h"

/* GU goes through an idle update on drawn returns, then interpolates
 * from rest for six/eight updates. It samples the first key twice at
 * the end of this blend. Keep a short, forward-only speed floor inside
 * the existing pre-collision pass. Never push a stop, pivot or dodge. */
static struct {
    Word actor, bank;
    unsigned area;
    uint16_t yaw;
    bool drawn;
    float age, rate;
} tail;

static void finish_item_step(Word actor)
{
    if (!actor || actor != local_hunter) return;
    Word bank = FIELD(Word, actor, 0xf18);
    unsigned area = FIELD(uint8_t, actor, ROLL_AREA);
    uint16_t yaw = FIELD(uint16_t, actor, HEADING);
    bool drawn = (FIELD(uint8_t, actor, 0x2749) & 1) != 0;
    float step = FIELD(float, actor, 0x1c);
    if (!bank || !(step > 0.f && step <= 2.f) || FIELD(uint8_t, actor, PHYSICS_MODE) ||
        (FIELD(Word, actor, HUNTER_ITEM_STATUS) & 0x400) ||
        FIELD(uint16_t, actor, STICK_MAGNITUDE) < 102 || forge_graphics_isMenuOpen()) {
        tail.actor = 0;
        return;
    }
    if (owns_drink(actor)) {
        float rate = drink_gait.root_rate[1];
        tail.actor = 0;
        if (medicine.drink_pose && rate > .25f && rate < 12.f) {
            tail.actor = actor;
            tail.area = area;
            tail.bank = bank;
            tail.drawn = drawn;
            tail.yaw = yaw;
            tail.age = 0.f;
            tail.rate = rate;
        }
        return;
    }
    if (tail.actor != actor) return;
    Word motion = FIELD(uint16_t, actor, MAIN_MOTION);
    /* A dash away from a large monster can go through 2:2 and
       immediately bind 2:13. Both paths repeat key zero. */
    bool escape = is_action(actor, 2, 13) && motion == 38;
    bool sprint = !drawn && (escape || (is_action(actor, 2, FIELD_DASH_ACTION) && motion == 3)) &&
                  field_sprint_held();
    bool returning = drawn ? (is_action(actor, 2, 0) && motion == 1284) ||
                     (is_action(actor, 1, 0) && motion == 1281 && tail.age < 1.5f && !field_sprint_held()) :
                     sprint || (is_action(actor, 2, FIELD_RUN_ACTION) && motion == 3);
    if (!returning || area != tail.area || bank != tail.bank || drawn != tail.drawn ||
        tail.age >= 10.f || FIELD(float, actor, MAIN_FRAME) > 1.f ||
        (uint16_t)(yaw - tail.yaw + 4096) > 8192 ||
        (uint16_t)(input_heading(actor) - yaw + 4096) > 8192 || scroll_menu_open()) {
        tail.actor = 0;
        return;
    }
    float dx = FIELD(float, actor, 0x40) - FIELD(float, actor, 0x1000);
    float dz = FIELD(float, actor, 0x48) - FIELD(float, actor, 0x1008);
    float native = (dx * hopper_sine(yaw) + dz * hopper_sine(yaw + 16384u)) / step;
    if (!(native >= -.01f && native < 12.f)) { tail.actor = 0; return; }
    float cap = drawn ? 7.1f : escape ? 9.7f : sprint ? 8.1f : 4.5f;
    /* Releasing R just before the handoff must still slow promptly. */
    if (!drawn && !sprint && tail.rate > cap + .65f * step) cap = tail.rate - .65f * step;
    if (tail.rate > cap) tail.rate = cap;
    if (native < tail.rate)
        apply_drink_step(actor, yaw, 0.f, step * (tail.rate - native), false);
    else tail.rate = native;
    tail.age += step;
}

bool item_install(Word address, const unsigned *layout)
{
    if (!address || base) return false;
    for (unsigned i = 0; i < DRINK_POSE_TRACKS; i++)
        if (drink_track_ids[i] != layout[i]) return false;
    base = address;
    install_mobile_medicine();
    if (!drink_pose_ready || !native_run_stamina || !native_item_damage) {
        medicine_ready = drink_pose_ready = false;
        return false;
    }
    return true;
}

bool item_starting(Word actor)
{
    return actor && actor == local_hunter && is_action(actor, 1, MEDICINE_START) &&
           !medicine.actor && medicine_dose(FIELD(uint16_t, actor, MEDICINE_ITEM)) &&
           FIELD(float, actor, MAIN_FRAME) <= 1.f;
}

void item_update(Word actor, float stride, float cycle, float closing)
{
    if (!drink_pose_ready) return;
    local_hunter = actor;
    if (!combat_active(actor)) actor = 0;
    if (actor && (FIELD(uint8_t, actor, PHYSICS_MODE) ||
                  (FIELD(Word, actor, HUNTER_ITEM_STATUS) & 0x400))) actor = 0;
    if (!actor || tail.actor != actor) tail.actor = 0;
    /* R+Y is also the drawn SnS item command. A short press should not
       start a dash, spend stamina and then play a run-to-walk transition.
       A deliberate second press or a continued hold still runs. */
    if (!actor || !(FIELD(uint8_t, actor, 0x2749) & 1) || !is_action(actor, 1, MEDICINE_START))
        guard_chord = guard_stride = false;
    else if (!owns_drink(actor)) {
        guard_chord = sprint_input();
        /* Already moving at the drawn run speed. Carry that footfall until
           R lifts, otherwise sustained R brakes and accelerates twice. */
        guard_stride = guard_chord && drink_entry_matches(actor, FIELD(uint8_t, actor, ROLL_AREA)) &&
                       FIELD(uint16_t, actor, STICK_MAGNITUDE) >= 102 &&
                       FIELD(float, actor, ROLL_STAMINA) >= RISE_RUN_STAMINA_LIMIT &&
                       drink_entry_gait.rate[1] > 6.f && drink_entry_gait.rate[1] < 9.f;
    } else if (!sprint_input() || medicine.raise_elapsed >= 18.f) {
        if (guard_stride && !sprint_input() && drink_gait.gait == DRINK_RUN &&
            FIELD(uint16_t, actor, STICK_MAGNITUDE) >= FIELD_STICK_MIN)
            bind_drink_gait(DRINK_WALK, matched_drink_phase(DRINK_WALK), 10, false);
        guard_chord = guard_stride = false;
    }
    update_medicine(actor);
    /* A Y tap can land on the single idle tick after the sheath. The
       following item has no run-start from which to inherit a stride. */
    if (actor && closing > 0.f && is_action(actor, 1, 0) && FIELD(uint16_t, actor, 0x2508) == 1 &&
        (FIELD(uint16_t, actor, 0x250c) == 3 || FIELD(uint16_t, actor, 0x250c) == 162) &&
        FIELD(float, actor, MAIN_FRAME) < 1.f && FIELD(uint16_t, actor, STICK_MAGNITUDE) >= 102 &&
        !forge_graphics_isMenuOpen()) {
        drink_entry_gait.actor = actor;
        drink_entry_gait.area = FIELD(uint8_t, actor, ROLL_AREA);
        drink_entry_gait.source = FIELD_WALK_LOOP;
        drink_entry_gait.frame = 0.f;
        drink_entry_gait.rate[0] = 0.f;
        drink_entry_gait.rate[1] = closing;
    }
    /* The visible walk/run phase can be different from the GU clock.
       Seed from the step already being displayed, including a carried step. */
    if (actor && drink_entry_gait.actor == actor && cycle > 0.f && stride >= 0.f && stride <= cycle) {
        float end = drink_entry_gait.source == FIELD_WALK_LOOP ? DRINK_WALK_END : DRINK_RUN_END;
        drink_entry_gait.frame = stride * end / cycle;
    }
}

bool item_pose(Word actor, Pose *out)
{
    if (!actor || actor != local_hunter || !owns_drink(actor) || !medicine.drink_pose ||
        FIELD(uint16_t, actor, MEDICINE_ITEM) != medicine.item) return false;
    unsigned motion = FIELD(uint16_t, actor, MAIN_MOTION);
    if (motion != MEDICINE_RAISE_MOTION && motion != MEDICINE_USE_MOTION) return false;
    struct FieldSlopeRow pose[DRINK_POSE_TRACKS];
    build_drink_pose(actor, pose);
    for (unsigned i = 0; i < DRINK_POSE_TRACKS; ++i)
        for (unsigned k = 0; k < 4; ++k) out->track[i].v[k] = pose[i].value.axes[k];
    return true;
}
