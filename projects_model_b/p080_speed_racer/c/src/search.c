#include "common.h"

static int compare_leaderboard(const void *left, const void *right) {
    const Racer *a = (const Racer *)left;
    const Racer *b = (const Racer *)right;
    if (a->points != b->points) return a->points > b->points ? -1 : 1;
    int64_t left_best = a->best_ms > 0 ? a->best_ms : INT64_C(1000000000);
    int64_t right_best = b->best_ms > 0 ? b->best_ms : INT64_C(1000000000);
    if (left_best != right_best) return left_best < right_best ? -1 : 1;
    return strcmp(a->id, b->id);
}

StatusCode srch_filter(Registry *registry, const CommandLine *command) {
    static const char *const optional[] = {"vehicle", "min_speed"};
    if (!lex_require(command, NULL, 0, optional, 2)) return ST_SYNTAX;
    const char *vehicle_value = lex_value(command, "vehicle");
    const char *speed_value = lex_value(command, "min_speed");
    char vehicle[16] = "";
    int64_t min_speed = 0;
    if (vehicle_value != NULL) {
        if (!lex_choice(vehicle_value, DOM_VEHICLES, 3, vehicle, sizeof(vehicle))) {
            return ST_BAD_ARG;
        }
    }
    if (speed_value != NULL && !lex_parse_int(speed_value, 0, 120, &min_speed)) {
        return ST_BAD_ARG;
    }
    int matches = 0;
    int count = 0;
    Racer *entries = reg_snapshot(registry, &count);
    for (int pass = 0; pass < 2; pass++) {
        if (pass == 1) printf("FILTER count=%d\n", matches);
        for (int i = 0; i < count; i++) {
            int effective[3];
            dom_effective(&entries[i], effective);
            if (vehicle_value != NULL && strcmp(entries[i].vehicle, vehicle) != 0) continue;
            if (speed_value != NULL && effective[0] < min_speed) continue;
            if (pass == 0) {
                matches++;
            } else {
                printf("ROW id=%s vehicle=%s speed=%d accel=%d handling=%d points=%" PRId64 "\n",
                       entries[i].id, entries[i].vehicle, effective[0],
                       effective[1], effective[2], entries[i].points);
            }
        }
    }
    free(entries);
    return ST_OK;
}

StatusCode srch_leaderboard(Registry *registry, int64_t top) {
    if (top < 1) return ST_BAD_ARG;
    int count = 0;
    Racer *entrants = reg_snapshot(registry, &count);
    qsort(entrants, (size_t)count, sizeof(Racer), compare_leaderboard);
    int limit = (int)(top < count ? top : count);
    printf("LEADERBOARD top=%" PRId64 " count=%d\n", top, limit);
    for (int index = 0; index < limit; index++) {
        printf("LEAD rank=%d id=%s points=%" PRId64 " races=%" PRId64 " best_ms=%" PRId64 "\n",
               index + 1, entrants[index].id, entrants[index].points, entrants[index].races,
               entrants[index].best_ms);
    }
    free(entrants);
    return ST_OK;
}
