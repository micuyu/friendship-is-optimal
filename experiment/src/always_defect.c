#include "always_defect.h"

void always_defect_init(AlwaysDefectState *state) {
    (void)state;
}

Action always_defect_move(AlwaysDefectState *state) {
    (void)state;
    return DEFECT;
}

void always_defect_update(AlwaysDefectState *state, Action opponent) {
    (void)state;
    (void)opponent;
}
