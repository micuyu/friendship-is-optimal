

#include <stdlib.h>
#include "trust_v1.h"

#define ALPHA 0.1
#define BETA 0.1

void trust_v1_init(TrustV1State *state) {
    state->trust = 0.5;
}

Action trust_v1_move(TrustV1State *state) {
    double r = (double)rand() / RAND_MAX;

    return (r < state->trust) ? COOPERATE : DEFECT;
}

void trust_v1_update(TrustV1State *state, Action opponent) {
    if (opponent == COOPERATE) {
        state->trust += ALPHA;
    } else {
        state->trust -= BETA;
    }

    if (state->trust > 1.0) state->trust = 1.0;
    if (state->trust < 0.0) state->trust = 0.0;
}
