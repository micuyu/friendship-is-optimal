

#include <stdlib.h>
#include "trust_v2.h"

void trust_v2_init(TrustV2State *state) {
    state->history_count = 0;
    state->trust = 0.5;
}

Action trust_v2_move(TrustV2State *state) {
    double r = (double)rand() / RAND_MAX;

    return (r < state->trust) ? COOPERATE : DEFECT;
}

void trust_v2_update(TrustV2State *state, Action opponent) {

    if (state->history_count < WINDOW) {
        state->history[state->history_count] = opponent;
        state->history_count++;
    } else {
        for (int i = 0; i < WINDOW - 1; i++) {
            state->history[i] = state->history[i + 1];
        }

        state->history[WINDOW - 1] = opponent;
    }

    int cooperation = 0;

    for (int i = 0; i < state->history_count; i++) {
        if (state->history[i] == COOPERATE) {
            cooperation++;
        }
    }

    state->trust =
        (cooperation + 0.5 * (WINDOW - state->history_count))
        / WINDOW;
}
