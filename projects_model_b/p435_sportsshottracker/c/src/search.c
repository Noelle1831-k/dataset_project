#include "common.h"

static const char *const FILTER_KEYS[] = {"type", "outcome", "min_dist", "max_dist"};

StatusCode srch_parse_filters(const Args *args, Filters *filters) {
    StatusCode status = lex_check_keys(args, FILTER_KEYS, 4);
    const char *raw;
    filters->has_type = false;
    filters->has_outcome = false;
    filters->type[0] = '\0';
    filters->outcome[0] = '\0';
    filters->min_dist = 0;
    filters->max_dist = 9999;
    if (status != ST_OK) {
        return status;
    }
    raw = lex_fetch(args, "type");
    if (raw != NULL) {
        status = lex_decode_choice(raw, SHOT_TYPES, SHOT_TYPE_COUNT, filters->type, TYPE_CAP);
        if (status != ST_OK) {
            return status;
        }
        filters->has_type = true;
    }
    raw = lex_fetch(args, "outcome");
    if (raw != NULL) {
        status = lex_decode_choice(raw, OUTCOMES, OUTCOME_COUNT, filters->outcome, OUTCOME_CAP);
        if (status != ST_OK) {
            return status;
        }
        filters->has_outcome = true;
    }
    raw = lex_fetch(args, "min_dist");
    if (raw != NULL) {
        status = lex_decode_int(raw, 0, 9999, &filters->min_dist);
        if (status != ST_OK) {
            return status;
        }
    }
    raw = lex_fetch(args, "max_dist");
    if (raw != NULL) {
        status = lex_decode_int(raw, 0, 9999, &filters->max_dist);
        if (status != ST_OK) {
            return status;
        }
    }
    if (filters->min_dist > filters->max_dist) {
        return ST_RANGE;
    }
    return ST_OK;
}

bool srch_matches(const Shot *shot, const Filters *filters) {
    if (filters->has_type && strcmp(shot->shot_type, filters->type) != 0) {
        return false;
    }
    if (filters->has_outcome && strcmp(shot->outcome, filters->outcome) != 0) {
        return false;
    }
    if (shot->dist < filters->min_dist || shot->dist > filters->max_dist) {
        return false;
    }
    return true;
}

int srch_select(const Shot *shots, int count, const Filters *filters, Shot *out, int cap) {
    int idx;
    int found = 0;
    for (idx = 0; idx < count && found < cap; idx++) {
        if (srch_matches(&shots[idx], filters)) {
            out[found] = shots[idx];
            found++;
        }
    }
    return found;
}

int srch_sort_distance(const Shot *shots, int count, Shot *out, int cap) {
    int idx;
    int sorted = 0;
    for (idx = 0; idx < count && sorted < cap; idx++) {
        int pos = sorted - 1;
        Shot key = shots[idx];
        while (pos >= 0 && (out[pos].dist > key.dist ||
                            (out[pos].dist == key.dist && out[pos].shot_id > key.shot_id))) {
            out[pos + 1] = out[pos];
            pos--;
        }
        out[pos + 1] = key;
        sorted++;
    }
    return sorted;
}

static bool srch_entry_before(const Entry *left, const Entry *right, const char *metric) {
    if (strcmp(metric, "acc") == 0) {
        if (left->acc_bps != right->acc_bps) {
            return left->acc_bps > right->acc_bps;
        }
        if (left->made != right->made) {
            return left->made > right->made;
        }
    } else if (strcmp(metric, "made") == 0) {
        if (left->made != right->made) {
            return left->made > right->made;
        }
    } else if (left->attempts != right->attempts) {
        return left->attempts > right->attempts;
    }
    return strcmp(left->athlete_id, right->athlete_id) < 0;
}

void srch_rank_athletes(Entry *entries, int count, const char *metric) {
    int idx;
    for (idx = 1; idx < count; idx++) {
        Entry key = entries[idx];
        int pos = idx - 1;
        while (pos >= 0 && srch_entry_before(&key, &entries[pos], metric)) {
            entries[pos + 1] = entries[pos];
            pos--;
        }
        entries[pos + 1] = key;
    }
    for (idx = 0; idx < count; idx++) {
        entries[idx].rank = (int64_t)idx + 1;
    }
}

bool srch_parse_metric(const char *text, char *out, size_t cap) {
    return lex_decode_choice(text, METRICS, METRIC_COUNT, out, cap) == ST_OK;
}
