#include "app.h"

void do_stats(App *app, const Tokens *args, Output *out) {
    if (args->count != 0) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    Engine *eng = &app->engine;
    int finished = 0;
    int sum_best = 0;
    int min_best = 0;
    int max_best = 0;
    int nitro_total = 0;
    int max_wins = 0;
    char best_id[MAX_ID_LEN + 1];
    char leader_id[MAX_ID_LEN + 1];
    strcpy(best_id, "-");
    strcpy(leader_id, "-");
    for (int i = 0; i < eng->car_count; i += 1) {
        Car *car = &eng->cars[i];
        nitro_total += car->nitro;
        if (car->wins > max_wins) {
            max_wins = car->wins;
            strcpy(leader_id, car->id);
        } else if (car->wins == max_wins && car->wins > 0) {
            if (strcmp(car->id, leader_id) < 0) {
                strcpy(leader_id, car->id);
            }
        }
        if (car->best <= 0) {
            continue;
        }
        finished += 1;
        sum_best += car->best;
        if (finished == 1) {
            min_best = car->best;
            max_best = car->best;
            strcpy(best_id, car->id);
            continue;
        }
        if (car->best < min_best) {
            min_best = car->best;
            strcpy(best_id, car->id);
        } else if (car->best == min_best && strcmp(car->id, best_id) < 0) {
            strcpy(best_id, car->id);
        }
        if (car->best > max_best) {
            max_best = car->best;
        }
    }
    int average = 0;
    int spread = 0;
    if (finished > 0) {
        average = sum_best / finished;
        spread = max_best - min_best;
    }
    out_add(out, "STATS CARS=%d RACES=%d FINISHED=%d BEST=%s BESTTIME=%d AVG=%d SPREAD=%d NITRO=%d LEADER=%s",
            eng->car_count, eng->races_done, finished, best_id, min_best, average, spread,
            nitro_total, leader_id);
}
