

#ifndef TRUST_V1_H
#define TRUST_V1_H

#include "game.h"

void trust_v1_init(TrustV1State *state);
Action trust_v1_move(TrustV1State *state);
void trust_v1_update(TrustV1State *state, Action opponent);

#endif
