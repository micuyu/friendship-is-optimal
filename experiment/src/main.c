

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include "game.h"
#include "trust_v1.h"
#include "trust_v2.h"
#include "tit_for_tat.h"
#include "always_defect.h"

#define DEFAULT_REPETITIONS 1000
#define DEFAULT_ROUNDS 100

static const char *strategy_names[STRATEGY_COUNT] = {
    "Trust v1",
    "Trust v2",
    "Tit for Tat",
    "Always Defect"
};

// Создание игрока
static Player create_player(StrategyType type) {
    Player player;
    player.type = type;
    player.name = strategy_names[type];

    switch (type) {
        case TRUST_V1:
            trust_v1_init(&player.state.trust_v1);
            break;
        case TRUST_V2:
            trust_v2_init(&player.state.trust_v2);
            break;
        case TIT_FOR_TAT:
            tit_for_tat_init(&player.state.tft);
            break;
        case ALWAYS_DEFECT:
            always_defect_init(&player.state.always_defect);
            break;
        default:
            player.type = ALWAYS_DEFECT;
            always_defect_init(&player.state.always_defect);
            break;
    }

    return player;
}

// Выбор действия
static Action make_move(Player *player) {
    switch (player->type) {
        case TRUST_V1:
            return trust_v1_move(&player->state.trust_v1);
        case TRUST_V2:
            return trust_v2_move(&player->state.trust_v2);
        case TIT_FOR_TAT:
            return tit_for_tat_move(&player->state.tft);
        case ALWAYS_DEFECT:
            return always_defect_move(&player->state.always_defect);
        default:
            return DEFECT;
    }
}

// Обновление состояния игрока
static void update_player(Player *player, Action opponent_action) {
    switch (player->type) {
        case TRUST_V1:
            trust_v1_update(&player->state.trust_v1, opponent_action);
            break;
        case TRUST_V2:
            trust_v2_update(&player->state.trust_v2, opponent_action);
            break;
        case TIT_FOR_TAT:
            tit_for_tat_update(&player->state.tft, opponent_action);
            break;
        case ALWAYS_DEFECT:
            always_defect_update(&player->state.always_defect, opponent_action);
            break;
        default:
            break;
    }
}

// Начисление очков
static void calculate_score(Action a, Action b,
                            int *score_a, int *score_b) {
    if (a == COOPERATE && b == COOPERATE) {
        *score_a += 3;
        *score_b += 3;
    } else if (a == COOPERATE && b == DEFECT) {
        *score_b += 5;
    } else if (a == DEFECT && b == COOPERATE) {
        *score_a += 5;
    } else {
        *score_a += 1;
        *score_b += 1;
    }
}

// Результаты одной пары стратегий
typedef struct {
    double score_a_sum;
    double score_b_sum;
    unsigned long long cooperation_a;
    unsigned long long cooperation_b;
    unsigned long long wins_a;
    unsigned long long wins_b;
    unsigned long long draws;
} PairResults;

// Проведение серии игр
static PairResults run_pair(StrategyType type_a, StrategyType type_b,
                            int repetitions, int rounds) {
    PairResults result = {0};

    for (int repetition = 0; repetition < repetitions; repetition++) {
        Player a = create_player(type_a);
        Player b = create_player(type_b);

        int score_a = 0;
        int score_b = 0;

        for (int round = 0; round < rounds; round++) {
            Action action_a = make_move(&a);
            Action action_b = make_move(&b);

            calculate_score(action_a, action_b, &score_a, &score_b);

            if (action_a == COOPERATE)
                result.cooperation_a++;

            if (action_b == COOPERATE)
                result.cooperation_b++;

            update_player(&a, action_b);
            update_player(&b, action_a);
        }

        result.score_a_sum += score_a;
        result.score_b_sum += score_b;

        if (score_a > score_b)
            result.wins_a++;
        else if (score_b > score_a)
            result.wins_b++;
        else
            result.draws++;
    }

    return result;
}

int main(int argc, char *argv[]) {
    int repetitions = DEFAULT_REPETITIONS;
    int rounds = DEFAULT_ROUNDS;
    unsigned int seed = (unsigned int)time(NULL);

    if (argc > 5) {
        fprintf(stderr,
                "Usage: %s [repetitions] [rounds] [seed] [output_file]\n",
                argv[0]);
        return 1;
    }

    // Количество повторений
    if (argc > 1) {
        char *end = NULL;
        long value = strtol(argv[1], &end, 10);

        if (*argv[1] == '\0' || *end != '\0' ||
            value <= 0 || value > 10000000) {
            fprintf(stderr, "Invalid repetitions.\n");
            return 1;
        }

        repetitions = (int)value;
    }

    // Количество раундов
    if (argc > 2) {
        char *end = NULL;
        long value = strtol(argv[2], &end, 10);

        if (*argv[2] == '\0' || *end != '\0' ||
            value <= 0 || value > 10000000) {
            fprintf(stderr, "Invalid rounds.\n");
            return 1;
        }

        rounds = (int)value;
    }

    // Seed генератора случайных чисел
    if (argc > 3) {
        char *end = NULL;
        unsigned long value = strtoul(argv[3], &end, 10);

        if (*argv[3] == '\0' || *end != '\0' ||
            value > 4294967295UL) {
            fprintf(stderr, "Invalid seed.\n");
            return 1;
        }

        seed = (unsigned int)value;
    }

    srand(seed);

    // Формирование имени файла
    char results_file[256];

    if (argc > 4) {
        int length = snprintf(results_file, sizeof(results_file),
                              "%s", argv[4]);

        if (length < 0 || length >= (int)sizeof(results_file)) {
            fprintf(stderr, "Output filename is too long.\n");
            return 1;
        }
    } else {
        time_t now = time(NULL);
        struct tm *local_time = localtime(&now);

        if (local_time == NULL ||
            strftime(results_file, sizeof(results_file),
                     "results/results_%Y%m%d_%H%M%S.csv",
                     local_time) == 0) {
            fprintf(stderr, "Could not generate results filename.\n");
            return 1;
        }
    }

    printf("Experiment settings\n");
    printf("Repetitions per matchup: %d\n", repetitions);
    printf("Rounds per repetition:   %d\n", rounds);
    printf("Random seed:             %u\n", seed);
    printf("Ordered matchups:        %d\n\n",
           STRATEGY_COUNT * STRATEGY_COUNT);

    // Открытие CSV-файла
    FILE *csv = fopen(results_file, "w");

    if (csv == NULL) {
        perror("Could not create results file");
        return 1;
    }

    fprintf(csv,
        "strategy_a,strategy_b,repetitions,rounds,"
        "mean_score_a,mean_score_b,cooperation_percent_a,cooperation_percent_b,"
        "wins_a,wins_b,draws,seed\n");

    printf("%-16s | %-16s | %10s | %10s | %10s | %10s\n",
           "Strategy A", "Strategy B",
           "Mean A", "Mean B", "Coop A %", "Coop B %");

    printf("-----------------+------------------+------------+------------+------------+------------\n");

    // Турнир всех стратегий друг против друга
    for (int i = 0; i < STRATEGY_COUNT; i++) {
        for (int j = 0; j < STRATEGY_COUNT; j++) {
            PairResults r = run_pair((StrategyType)i,
                                     (StrategyType)j,
                                     repetitions, rounds);

            double mean_a = r.score_a_sum / repetitions;
            double mean_b = r.score_b_sum / repetitions;

            double total_moves = (double)repetitions * rounds;

            double coop_a = 100.0 * r.cooperation_a / total_moves;
            double coop_b = 100.0 * r.cooperation_b / total_moves;

            printf("%-16s | %-16s | %10.2f | %10.2f | %10.2f | %10.2f\n",
                   strategy_names[i], strategy_names[j],
                   mean_a, mean_b, coop_a, coop_b);

            fprintf(csv,
                "%s,%s,%d,%d,%.6f,%.6f,%.6f,%.6f,%llu,%llu,%llu,%u\n",
                strategy_names[i], strategy_names[j],
                repetitions, rounds,
                mean_a, mean_b, coop_a, coop_b,
                r.wins_a, r.wins_b, r.draws, seed);
        }
    }

    if (fclose(csv) != 0) {
        perror("Could not finish writing results");
        return 1;
    }

    printf("\nDetailed results saved to %s\n", results_file);
    printf("Every repetition starts with fresh strategy states.\n");

    return 0;
}
