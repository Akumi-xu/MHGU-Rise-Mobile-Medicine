/* Adapt the shared SnS and terrain solvers to GU's native skeleton pass.
 * The standalone plugin has no movement clip bank or persistent gait pose. */
#include "sword_arm.h"
typedef Word U;
typedef struct { Vec value; } Row;
typedef struct { U end; } ArmLoop;
static const ArmLoop sns_carry = {sizeof(sword_arm) / sizeof(sword_arm[0]) - 1};
_Static_assert(sizeof(sword_arm) > sizeof(sword_arm[0]), "empty carry loop");
#define R(a,o) FIELD(float,a,o)
#define H(a,o) FIELD(uint16_t,a,o)
#define B(a,o) FIELD(uint8_t,a,o)

static Vec mix(Vec a, Vec b, float t, bool rotation)
{
    Vec out;
    drink_blend(out.v, a.v, b.v, t, rotation);
    return out;
}

static Vec at(const ArmLoop *loop, float frame, U track)
{
    U k = (U)frame;
    if (k >= loop->end) return sword_arm[loop->end][track - 6];
    return mix(sword_arm[k][track - 6], sword_arm[k + 1][track - 6], frame - k, true);
}

static Vec compose(Vec a, Vec b)
{
    Vec q;
    for (U i = 0; i < 3; ++i) {
        U j = (i + 1) % 3, k = (i + 2) % 3;
        q.v[i] = a.v[3]*b.v[i] + a.v[i]*b.v[3] + a.v[j]*b.v[k] - a.v[k]*b.v[j];
    }
    q.v[3] = a.v[3]*b.v[3] - a.v[0]*b.v[0] - a.v[1]*b.v[1] - a.v[2]*b.v[2];
    return q;
}

static float heading_sin(U yaw) { return hopper_sine((uint16_t)yaw); }
static float smooth(float x) { return x <= 0 ? 0 : x >= 1 ? 1 : x*x*(3-2*x); }
static float vertical_axis(Vec q) { return 1.f - 2.f*(q.v[0]*q.v[0] + q.v[2]*q.v[2]); }
static float positive_root(float x)
{
    float result;
    __asm__("vsqrt.f32 %0, %1" : "=t"(result) : "t"(x));
    return result;
}
#include "../base_movement/use_item.inc"
#include "../base_movement/terrain.inc"

static void adjust_item_pose(Word actor, struct FieldSlopeRow *rows)
{
    bool sword = FIELD(Word, actor, 0) == base + 0x174a354 && (B(actor, 0x2749) & 1);
    float normal = R(actor, 0x1084);
    if (!sword && !(normal > .72f && normal < .9997f)) return;
    Pose pose;
    Row limbs[DRINK_POSE_TRACKS];
    for (U i = 0; i < DRINK_POSE_TRACKS; ++i)
        for (U j = 0; j < 4; ++j) pose.track[i].v[j] = rows[i].value.axes[j];
    if (sword) sword_item(actor, &pose);
    for (U i = 0; i < DRINK_POSE_TRACKS; ++i) limbs[i].value = pose.track[i];
    support_feet(actor, limbs, 1.f, false);
    for (U i = 0; i < DRINK_POSE_TRACKS; ++i)
        for (U j = 0; j < 4; ++j) rows[i].value.axes[j] = limbs[i].value.v[j];
}
#undef B
#undef H
#undef R
