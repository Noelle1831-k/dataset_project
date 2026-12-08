#include "common.h"

typedef struct {
    int64_t elapsed;
    char id[16];
} RaceResult;

static int compare_results(const void *left, const void *right) {
    const RaceResult *a = (const RaceResult *)left;
    const RaceResult *b = (const RaceResult *)right;
    if (a->elapsed != b->elapsed) return a->elapsed < b->elapsed ? -1 : 1;
    return strcmp(a->id, b->id);
}

StatusCode ops_register(Registry *registry, const CommandLine *command) {
    static const char *const required[] = {"id", "vehicle", "speed", "accel", "handling"};
    if (!lex_require(command, required, 5, NULL, 0)) return ST_SYNTAX;
    char id[16];
    char vehicle[16];
    int64_t speed = 0, accel = 0, handling = 0;
    if (!lex_valid_id(lex_value(command, "id"), id, sizeof(id)) ||
        !lex_choice(lex_value(command, "vehicle"), DOM_VEHICLES, 3, vehicle, sizeof(vehicle))) {
        return ST_BAD_ARG;
    }
    if (!lex_parse_int(lex_value(command, "speed"), 1, 100, &speed) ||
        !lex_parse_int(lex_value(command, "accel"), 1, 100, &accel) ||
        !lex_parse_int(lex_value(command, "handling"), 1, 100, &handling)) {
        return ST_BAD_ARG;
    }
    Racer racer;
    if (!dom_build_racer(id, vehicle, (int)speed, (int)accel, (int)handling, &racer)) {
        return ST_BAD_ARG;
    }
    StatusCode status = reg_add(registry, &racer);
    if (status == ST_OK) printf("OK REGISTERED %s %s\n", racer.id, racer.vehicle);
    return status;
}

StatusCode ops_tune(Registry *registry, const CommandLine *command) {
    static const char *const required[] = {"id", "setup"};
    if (!lex_require(command, required, 2, NULL, 0)) return ST_SYNTAX;
    char id[16];
    char setup[16];
    if (!lex_valid_id(lex_value(command, "id"), id, sizeof(id)) ||
        !lex_choice(lex_value(command, "setup"), DOM_SETUPS, 3, setup, sizeof(setup))) {
        return ST_BAD_ARG;
    }
    Racer *racer = reg_find(registry, id);
    if (racer == NULL) return ST_NOT_FOUND;
    strncpy(racer->setup, setup, sizeof(racer->setup) - 1);
    racer->setup[sizeof(racer->setup) - 1] = '\0';
    printf("OK TUNED %s %s\n", racer->id, racer->setup);
    return ST_OK;
}

StatusCode ops_race(Registry *registry, const CommandLine *command) {
    static const char *const required[] = {"track", "weather"};
    if (!lex_require(command, required, 2, NULL, 0)) return ST_SYNTAX;
    char track[16];
    char weather[16];
    if (!lex_choice(lex_value(command, "track"), DOM_TRACKS, 3, track, sizeof(track)) ||
        !lex_choice(lex_value(command, "weather"), DOM_WEATHERS, 3, weather, sizeof(weather))) {
        return ST_BAD_ARG;
    }
    int count = 0;
    Racer *entrants = reg_snapshot(registry, &count);
    if (count == 0) {
        free(entrants);
        return ST_EMPTY;
    }
    RaceResult *results = (RaceResult *)malloc((size_t)count * sizeof(RaceResult));
    if (results == NULL) {
        free(entrants);
        return ST_BAD_ARG;
    }
    for (int i = 0; i < count; i++) {
        results[i].elapsed = met_simulate(&entrants[i], track, weather);
        memcpy(results[i].id, entrants[i].id, sizeof(results[i].id));
    }
    qsort(results, (size_t)count, sizeof(RaceResult), compare_results);
    printf("RACE %s %s\n", track, weather);
    for (int index = 0; index < count; index++) {
        int place = index + 1;
        Racer *racer = reg_find(registry, results[index].id);
        int64_t gain = (int64_t)(count - place) * 10 + (place == 1 ? 20 : 0);
        racer->points += gain;
        racer->races += 1;
        if (racer->best_ms == 0 || results[index].elapsed < racer->best_ms) {
            racer->best_ms = results[index].elapsed;
        }
        printf("RANK %d %s %" PRId64 " %" PRId64 "\n", place, racer->id,
               results[index].elapsed, gain);
    }
    printf("SUMMARY racers=%d winner=%s best_ms=%" PRId64 "\n", count,
           results[0].id, results[0].elapsed);
    free(results);
    free(entrants);
    return ST_OK;
}
