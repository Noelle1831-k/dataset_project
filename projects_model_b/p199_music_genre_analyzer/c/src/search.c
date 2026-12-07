#include "common.h"

void srch_spec_init(FilterSpec *spec) {
    memset(spec, 0, sizeof(*spec));
    spec->max_confidence = 10000;
    spec->max_energy = 100;
    spec->max_tempo = 300;
    strncpy(spec->sort_field, "id", MAX_GENRE - 1);
    strncpy(spec->direction, "asc", MAX_GENRE - 1);
}

static bool srch_matches(const Track *track, const FilterSpec *spec) {
    if (spec->has_genre && strcmp(track->genre, spec->genre) != 0) return false;
    if (spec->has_min_confidence && track->confidence < spec->min_confidence) return false;
    if (spec->has_max_confidence && track->confidence > spec->max_confidence) return false;
    if (spec->has_min_energy && track->energy < spec->min_energy) return false;
    if (spec->has_max_energy && track->energy > spec->max_energy) return false;
    if (spec->has_max_tempo && track->tempo > spec->max_tempo) return false;
    return true;
}

static int64_t srch_field(const Track *track, const char *field) {
    if (strcmp(field, "confidence") == 0) return track->confidence;
    if (strcmp(field, "energy") == 0) return track->energy;
    return track->tempo;
}

static int srch_compare(const Track *left, const Track *right, const FilterSpec *spec) {
    if (strcmp(spec->sort_field, "id") == 0) {
        int result = strcmp(left->id, right->id);
        return strcmp(spec->direction, "desc") == 0 ? -result : result;
    }
    int64_t left_value = srch_field(left, spec->sort_field);
    int64_t right_value = srch_field(right, spec->sort_field);
    if (left_value != right_value) {
        int result = left_value < right_value ? -1 : 1;
        return strcmp(spec->direction, "desc") == 0 ? -result : result;
    }
    return strcmp(left->id, right->id);
}

static void srch_insertion_sort(Track *items, int count, const FilterSpec *spec) {
    for (int index = 1; index < count; index++) {
        Track key = items[index];
        int cursor = index - 1;
        while (cursor >= 0 && srch_compare(&items[cursor], &key, spec) > 0) {
            items[cursor + 1] = items[cursor];
            cursor--;
        }
        items[cursor + 1] = key;
    }
}

int srch_filter(const Registry *registry, const FilterSpec *spec, Track *out, int capacity) {
    int count = 0;
    for (int index = 0; index < reg_count(registry) && count < capacity; index++) {
        const Track *track = reg_at(registry, index);
        if (track != NULL && srch_matches(track, spec)) {
            out[count++] = *track;
        }
    }
    srch_insertion_sort(out, count, spec);
    if (spec->has_limit && count > spec->limit) {
        count = (int)spec->limit;
    }
    return count;
}

static int srch_rank_compare(const Track *left, const Track *right, const char *metric) {
    int64_t left_value = srch_field(left, metric);
    int64_t right_value = srch_field(right, metric);
    if (left_value != right_value) {
        return left_value > right_value ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_rank(const Registry *registry, const char *metric, const char *genre,
               bool has_genre, int64_t limit, TrackList *eligible, TrackList *top) {
    eligible->count = 0;
    for (int index = 0; index < reg_count(registry); index++) {
        const Track *track = reg_at(registry, index);
        if (track != NULL && (!has_genre || strcmp(track->genre, genre) == 0)) {
            eligible->items[eligible->count++] = *track;
        }
    }
    for (int index = 1; index < eligible->count; index++) {
        Track key = eligible->items[index];
        int cursor = index - 1;
        while (cursor >= 0 && srch_rank_compare(&eligible->items[cursor], &key, metric) > 0) {
            eligible->items[cursor + 1] = eligible->items[cursor];
            cursor--;
        }
        eligible->items[cursor + 1] = key;
    }
    top->count = eligible->count < limit ? eligible->count : (int)limit;
    for (int index = 0; index < top->count; index++) {
        top->items[index] = eligible->items[index];
    }
}
