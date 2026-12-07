#include "app.h"

static int int_cmp(const void *pa, const void *pb) {
    int a = *(const int *)pa;
    int b = *(const int *)pb;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

static int integer_mean(const int *values, int count) {
    if (count == 0) {
        return 0;
    }
    int total = 0;
    int pos = 0;
    while (pos < count) {
        total += values[pos];
        pos += 1;
    }
    return total / count;
}

static int lower_median(int *values, int count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int), int_cmp);
    int index = (count - 1) / 2;
    return values[index];
}

static int top_threat(const App *app) {
    int best = 0;
    int pos = 0;
    while (pos < app->enemy_count) {
        if (app->enemies[pos].alive && app->enemies[pos].threat > best) {
            best = app->enemies[pos].threat;
        }
        pos += 1;
    }
    return best;
}

static int kill_basis_points(const App *app) {
    if (app->shots == 0) {
        return 0;
    }
    return app->kills * 10000 / app->shots;
}

void cmd_stats(App *app, Tokens *args, char *out) {
    if (args->count != 0) {
        strcpy(out, "ERR ARG_COUNT");
        return;
    }
    int values[MAX_ENEMIES];
    int count = 0;
    int pos = 0;
    while (pos < app->enemy_count) {
        if (app->enemies[pos].alive) {
            values[count] = app->enemies[pos].hp;
            count += 1;
        }
        pos += 1;
    }
    snprintf(out, OUT_MAX,
             "OK STATS tick=%d hp=%d max_hp=%d ammo=%d ammo_cap=%d armor=%d "
             "cover=%d score=%d kills=%d shots=%d kill_bp=%d alive=%d dead=%d "
             "threat=%d avg_hp=%d med_hp=%d top_threat=%d status=%s",
             app->tick, app->hp, app->max_hp, app->ammo, app->ammo_cap,
             app->armor, app->cover, app->score, app->kills, app->shots,
             kill_basis_points(app), alive_count(app), dead_count(app),
             total_threat(app), integer_mean(values, count),
             lower_median(values, count), top_threat(app), app->status);
}
