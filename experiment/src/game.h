#ifndef GAME_H
#define GAME_H

typedef enum {
    COOPERATE,
    DEFECT
} Action;

typedef struct {
    double trust;
} TrustV1State;

#define WINDOW 5

typedef struct {
    Action history[WINDOW];
    int history_count;
    double trust;
} TrustV2State;

typedef struct {
    Action previous_opponent_action;
} TitForTatState;

typedef struct {
    int unused;
} AlwaysDefectState;

typedef union {
    TrustV1State trust_v1;
    TrustV2State trust_v2;
    TitForTatState tft;
    AlwaysDefectState always_defect;
} StrategyState;

typedef enum {
    TRUST_V1,
    TRUST_V2,
    TIT_FOR_TAT,
    ALWAYS_DEFECT,
    STRATEGY_COUNT
} StrategyType;

typedef struct {
    StrategyType type;
    StrategyState state;
    const char *name;
} Player;

#endif
