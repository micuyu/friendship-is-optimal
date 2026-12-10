#ifndef ALWAYS_DEFECT_H
#define ALWAYS_DEFECT_H

#include "game.h"

void always_defect_init(AlwaysDefectState *state);
Action always_defect_move(AlwaysDefectState *state);
void always_defect_update(AlwaysDefectState *state, Action opponent);

#endif
