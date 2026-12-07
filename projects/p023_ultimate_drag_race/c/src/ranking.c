#include "app.h"

static int comes_first(const Car *first, const Car *second) {
    if (first->best != second->best) {
        return first->best < second->best;
    }
    return strcmp(first->id, second->id) < 0;
}

void do_rank(App *app, const Tokens *args, Output *out) {
    if (args->count != 1) {
        out_add(out, "ERR SYNTAX");
        return;
    }
    int limit = 0;
    if (!parse_range(args->items[0], 1, MAX_CARS, &limit)) {
        out_add(out, "ERR ARG");
        return;
    }
    Engine *eng = &app->engine;
    Car ranked[MAX_CARS];
    int count = 0;
    for (int i = 0; i < eng->car_count; i += 1) {
        if (eng->cars[i].best > 0) {
            ranked[count] = eng->cars[i];
            count += 1;
        }
    }
    if (count == 0) {
        out_add(out, "RANK EMPTY");
        return;
    }
    for (int i = 1; i < count; i += 1) {
        Car key = ranked[i];
        int j = i - 1;
        while (j >= 0 && !comes_first(&ranked[j], &key)) {
            ranked[j + 1] = ranked[j];
            j -= 1;
        }
        ranked[j + 1] = key;
    }
    int shown = 0;
    for (int i = 0; i < count; i += 1) {
        if (shown >= limit) {
            break;
        }
        shown += 1;
        out_add(out, "RANK %d %s %d %d %d", shown, ranked[i].id, ranked[i].best,
                ranked[i].wins, ranked[i].races);
    }
    out_add(out, "RANK END %d", shown);
}
