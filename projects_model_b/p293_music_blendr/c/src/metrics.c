#include "common.h"

static int compare_values(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

const char *met_status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "EXISTS";
        case ST_SYNTAX: return "SYNTAX";
        default: return "OK";
    }
}

int64_t met_metric_value(const Track *track, const char *metric) {
    if (strcmp(metric, "bpm") == 0) return track->bpm;
    if (strcmp(metric, "gain") == 0) return track->gain;
    if (strcmp(metric, "beats") == 0) return track->beats;
    return dom_energy(track);
}

void met_print_track(const Track *track) {
    printf("TRACK id=%s bpm=%" PRId64 " gain=%" PRId64 " beats=%" PRId64
           " energy=%" PRId64 "\n",
           track->id, track->bpm, track->gain, track->beats, dom_energy(track));
}

void met_print_action(const char *action, const Track *track) {
    printf("OK %s id=%s bpm=%" PRId64 " gain=%" PRId64 " beats=%" PRId64
           " energy=%" PRId64 "\n",
           action, track->id, track->bpm, track->gain, track->beats,
           dom_energy(track));
}

void met_print_rank(const RankRow *row) {
    printf("RANK %d id=%s value=%" PRId64 "\n",
           row->position, row->track.id, row->value);
}

void met_print_summary(const Registry *registry) {
    int64_t values[MAX_TRACKS];
    int count = registry->count;
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        values[i] = dom_energy(&registry->items[i]);
        total += values[i];
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_values);
    int middle = count / 2;
    int64_t median = (count % 2 == 0)
        ? (values[middle - 1] + values[middle]) / 2
        : values[middle];
    printf("SUMMARY count=%d mean=%" PRId64 " median=%" PRId64 " max=%" PRId64 "\n",
           count, total / count, median, values[count - 1]);
}
