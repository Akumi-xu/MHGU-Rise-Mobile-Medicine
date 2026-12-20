/* One movement skeleton and one medicine simulation share this interface.
 * Only the pose values are passed to the renderer, never donor pointers. */
#pragma once
#include <stdbool.h>
#include <stdint.h>

typedef struct { float v[4]; } Vec;
typedef struct { Vec track[20]; } Pose;
bool item_install(uint32_t base_address, const unsigned *layout);
void item_update(uint32_t actor, float stride, float cycle, float closing);
bool item_starting(uint32_t actor);
bool item_pose(uint32_t actor, Pose *out);
