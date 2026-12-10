

#include "tit_for_tat.h"

void tit_for_tat_init(TitForTatState *state) {
    state->previous_opponent_action = COOPERATE;
}

Action tit_for_tat_move(TitForTatState *state) {
    return state->previous_opponent_action;
}

void tit_for_tat_update(TitForTatState *state, Action opponent) {
    state->previous_opponent_action = opponent;
}
