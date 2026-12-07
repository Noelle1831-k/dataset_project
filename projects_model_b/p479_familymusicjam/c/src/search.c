#include "common.h"

static int srch_compare(const Track *left, const Track *right, int mode) {
    if (mode == SORT_ID) {
        return strcmp(left->id, right->id);
    }
    if (mode == SORT_TEMPO) {
        if (left->tempo != right->tempo) {
            return left->tempo < right->tempo ? -1 : 1;
        }
        return strcmp(left->id, right->id);
    }
    if (mode == SORT_BARS) {
        if (left->bars != right->bars) {
            return left->bars > right->bars ? -1 : 1;
        }
        return strcmp(left->id, right->id);
    }
    const int64_t left_score = dom_track_score(left);
    const int64_t right_score = dom_track_score(right);
    if (left_score != right_score) {
        return left_score > right_score ? -1 : 1;
    }
    if (left->level != right->level) {
        return left->level > right->level ? -1 : 1;
    }
    if (left->tempo != right->tempo) {
        return left->tempo < right->tempo ? -1 : 1;
    }
    return strcmp(left->id, right->id);
}

void srch_sort(Track *items, int count, int mode) {
    for (int i = 1; i < count; i += 1) {
        const Track key = items[i];
        int j = i - 1;
        while (j >= 0 && srch_compare(&items[j], &key, mode) > 0) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
    }
}

int srch_mode_from_name(const char *name) {
    if (strcmp(name, "score") == 0) {
        return SORT_SCORE;
    }
    if (strcmp(name, "tempo") == 0) {
        return SORT_TEMPO;
    }
    if (strcmp(name, "bars") == 0) {
        return SORT_BARS;
    }
    if (strcmp(name, "id") == 0) {
        return SORT_ID;
    }
    return -1;
}

static bool srch_accepts(const Track *track, const char *instrument,
                         bool has_min_level, int64_t min_level,
                         bool has_max_tempo, int64_t max_tempo) {
    if (instrument != NULL && strcmp(track->instrument, instrument) != 0) {
        return false;
    }
    if (has_min_level && track->level < min_level) {
        return false;
    }
    if (has_max_tempo && track->tempo > max_tempo) {
        return false;
    }
    return true;
}

Track *srch_filter(const Registry *registry, const char *instrument,
                   bool has_min_level, int64_t min_level,
                   bool has_max_tempo, int64_t max_tempo,
                   int mode, int *out_count) {
    Track *selected = NULL;
    int count = 0;
    int capacity = 0;
    for (int i = 0; i < registry->count; i += 1) {
        const Track *track = &registry->tracks[i];
        if (!srch_accepts(track, instrument, has_min_level, min_level, has_max_tempo, max_tempo)) {
            continue;
        }
        if (count >= capacity) {
            const int grown = capacity == 0 ? 8 : capacity * 2;
            Track *bigger = (Track *)realloc(selected, (size_t)grown * sizeof(Track));
            if (bigger == NULL) {
                free(selected);
                *out_count = 0;
                return NULL;
            }
            selected = bigger;
            capacity = grown;
        }
        selected[count] = *track;
        count += 1;
    }
    srch_sort(selected, count, mode);
    *out_count = count;
    return selected;
}

Track *srch_top_k(const Registry *registry, int64_t limit, int *out_count) {
    *out_count = 0;
    if (registry->count == 0) {
        return NULL;
    }
    Track *ordered = (Track *)malloc((size_t)registry->count * sizeof(Track));
    if (ordered == NULL) {
        return NULL;
    }
    memcpy(ordered, registry->tracks, (size_t)registry->count * sizeof(Track));
    srch_sort(ordered, registry->count, SORT_SCORE);
    int count = registry->count;
    if (limit < (int64_t)count) {
        count = (int)limit;
    }
    *out_count = count;
    return ordered;
}
