#include "common.h"

static const char *TRACKS[] = {"city", "desert", "alpine"};
static const char *VEHICLES[] = {"bolt", "comet", "titan"};

static int int64_compare(const void *left_ptr, const void *right_ptr) {
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) {
        return -1;
    }
    return left > right ? 1 : 0;
}

static int64_t median_of(int64_t *values, size_t count) {
    if (count == 0) {
        return 0;
    }
    qsort(values, count, sizeof(int64_t), int64_compare);
    size_t middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

StatusCode met_report(Registry *registry, const Params *params, int64_t tick) {
    StatusCode status = lex_reject_extra(params, (const char *[]){"track", "vehicle"}, 2);
    if (status != ST_OK) {
        return status;
    }
    const char *track = NULL;
    const char *vehicle = NULL;
    const char *raw = lex_value(params, "track");
    if (raw != NULL) {
        status = lex_parse_choice(raw, TRACKS, 3, &track);
        if (status != ST_OK) {
            return status;
        }
    }
    raw = lex_value(params, "vehicle");
    if (raw != NULL) {
        status = lex_parse_choice(raw, VEHICLES, 3, &vehicle);
        if (status != ST_OK) {
            return status;
        }
    }
    Racer **scope = NULL;
    if (reg_count(registry) > 0) {
        scope = malloc(reg_count(registry) * sizeof(Racer *));
        if (scope == NULL) {
            return ST_RANGE;
        }
    }
    size_t count = 0;
    for (size_t i = 0; i < reg_count(registry); ++i) {
        Racer *racer = &registry->items[i];
        if (track != NULL && strcmp(racer->track, track) != 0) {
            continue;
        }
        if (vehicle != NULL && strcmp(racer->vehicle, vehicle) != 0) {
            continue;
        }
        scope[count++] = racer;
    }
    int64_t total = 0;
    int64_t active = 0;
    int64_t finished = 0;
    const Racer *best = NULL;
    int64_t *progress = NULL;
    if (count > 0) {
        progress = malloc(count * sizeof(int64_t));
        if (progress == NULL) {
            free(scope);
            return ST_RANGE;
        }
    }
    for (size_t i = 0; i < count; ++i) {
        total += scope[i]->progress;
        progress[i] = scope[i]->progress;
        if (strcmp(scope[i]->status, "active") == 0) {
            active += 1;
        } else {
            finished += 1;
        }
        if (best == NULL || scope[i]->progress > best->progress ||
            (scope[i]->progress == best->progress &&
             strcmp(scope[i]->id, best->id) < 0)) {
            best = scope[i];
        }
    }
    int64_t racers = (int64_t)count;
    int64_t average = count == 0 ? 0 : total / racers;
    const char *best_id = best == NULL ? "-" : best->id;
    int64_t best_progress = best == NULL ? 0 : best->progress;
    printf("REPORT racers=%" PRId64 " active=%" PRId64 " finished=%" PRId64
           " avg_progress=%" PRId64 " median_progress=%" PRId64
           " best_id=%s best_progress=%" PRId64 " ticks=%" PRId64 "\n",
           racers, active, finished, average, median_of(progress, count),
           best_id, best_progress, tick);
    free(progress);
    free(scope);
    return ST_OK;
}
