#include "app.h"

static int count_status(World *world, int status) {
    int total = 0;
    for (int i = 0; i < world->car_count; i += 1) {
        if (world->cars[i].status == status) {
            total += 1;
        }
    }
    return total;
}

static int sum_positions(World *world) {
    int total = 0;
    for (int i = 0; i < world->car_count; i += 1) {
        total += world->cars[i].pos;
    }
    return total;
}

static int fastest_finish(World *world) {
    int best = -1;
    for (int i = 0; i < world->car_count; i += 1) {
        if (world->cars[i].status != STATUS_FINISHED) {
            continue;
        }
        if (best < 0 || world->cars[i].ticks < best) {
            best = world->cars[i].ticks;
        }
    }
    return best;
}

int cmd_stats(World *world, char **args, int argc, char *out, size_t out_size) {
    if (argc != 0) {
        return DASH_ARG;
    }
    (void)args;
    if (!world->has_race) {
        return DASH_NO_RACE;
    }
    Car *order[MAX_CARS];
    int total = order_cars(world, order, MAX_CARS);
    int running = count_status(world, STATUS_RUNNING);
    int finished = count_status(world, STATUS_FINISHED);
    int crashed = count_status(world, STATUS_CRASHED);
    int pos_sum = sum_positions(world);
    const char *lead = total > 0 ? order[0]->id : "-";
    int avg = total > 0 ? pos_sum / total : 0;
    int best = fastest_finish(world);
    char best_text[16];
    if (best < 0) {
        snprintf(best_text, sizeof(best_text), "-");
    } else {
        snprintf(best_text, sizeof(best_text), "%d", best);
    }
    snprintf(out, out_size,
             "STATS cars=%d running=%d finished=%d crashed=%d total_pos=%d lead=%s avg_pos=%d best_ticks=%s",
             total, running, finished, crashed, pos_sum, lead, avg, best_text);
    return DASH_OK;
}
