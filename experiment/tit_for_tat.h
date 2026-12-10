

#ifndef TIT_FOR_TAT_H
#define TIT_FOR_TAT_H

#include "game.h"

void tit_for_tat_init(TitForTatState *state);
Action tit_for_tat_move(TitForTatState *state);
void tit_for_tat_update(TitForTatState *state, Action opponent);

#endif
