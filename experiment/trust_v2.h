

#ifndef TRUST_V2_H
#define TRUST_V2_H

#include "game.h"

void trust_v2_init(TrustV2State *state);
Action trust_v2_move(TrustV2State *state);
void trust_v2_update(TrustV2State *state, Action opponent);

#endif
