#include "common.h"

static const char *TRACKS[] = {"city", "desert", "alpine"};
static const char *VEHICLES[] = {"bolt", "comet", "titan"};
static const char *STATUSES[] = {"active", "finished"};

static int rank_compare(const void *left_ptr, const void *right_ptr) {
    const Racer *left = *(Racer *const *)left_ptr;
    const Racer *right = *(Racer *const *)right_ptr;
    int left_finished = strcmp(left->status, "finished") == 0;
    int right_finished = strcmp(right->status, "finished") == 0;
    if (left_finished != right_finished) {
        return right_finished - left_finished;
    }
    if (left_finished) {
        if (left->finish_tick != right->finish_tick) {
            return left->finish_tick < right->finish_tick ? -1 : 1;
        }
        return strcmp(left->id, right->id);
    }
    if (left->progress != right->progress) {
        return left->progress > right->progress ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

StatusCode srch_leaderboard(Registry *registry, const Params *params) {
    StatusCode status = lex_reject_extra(params, (const char *[]){"track", "vehicle", "status", "top"}, 4);
    if (status != ST_OK) {
        return status;
    }
    const char *track = NULL;
    const char *vehicle = NULL;
    const char *racer_status = NULL;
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
    raw = lex_value(params, "status");
    if (raw != NULL) {
        status = lex_parse_choice(raw, STATUSES, 2, &racer_status);
        if (status != ST_OK) {
            return status;
        }
    }
    int64_t top = 10;
    raw = lex_value(params, "top");
    if (raw != NULL) {
        status = lex_parse_int(raw, 1, 100, &top);
        if (status != ST_OK) {
            return status;
        }
    }
    size_t capacity = reg_count(registry);
    Racer **selected = NULL;
    if (capacity > 0) {
        selected = malloc(capacity * sizeof(Racer *));
        if (selected == NULL) {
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
        if (racer_status != NULL && strcmp(racer->status, racer_status) != 0) {
            continue;
        }
        selected[count++] = racer;
    }
    if (count > 1) {
        qsort(selected, count, sizeof(Racer *), rank_compare);
    }
    size_t shown = (size_t)top < count ? (size_t)top : count;
    printf("LEADERBOARD count=%zu\n", shown);
    for (size_t i = 0; i < shown; ++i) {
        char rendered[256];
        dom_format_racer(selected[i], rendered, sizeof(rendered));
        printf("RANK=%zu %s\n", i + 1, rendered);
    }
    free(selected);
    return ST_OK;
}
