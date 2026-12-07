#include "common.h"

static const FilterSpec *active_spec = NULL;

static int64_t primary_value(const CueRef *row, const char *sort_key) {
    if (strcmp(sort_key, "start") == 0) {
        return row->cue->start_ms;
    }
    if (strcmp(sort_key, "end") == 0) {
        return row->cue->end_ms;
    }
    return row->cue->confidence;
}

static int compare_rows(const void *left_raw, const void *right_raw) {
    const CueRef *left = (const CueRef *)left_raw;
    const CueRef *right = (const CueRef *)right_raw;
    bool ascending = strcmp(active_spec->order, "asc") == 0;
    if (strcmp(active_spec->sort_key, "track") == 0) {
        int order = strcmp(left->track->track_id, right->track->track_id);
        if (order != 0) {
            return ascending ? order : -order;
        }
    } else {
        int64_t left_value = primary_value(left, active_spec->sort_key);
        int64_t right_value = primary_value(right, active_spec->sort_key);
        if (left_value != right_value) {
            if (ascending) {
                return left_value < right_value ? -1 : 1;
            }
            return left_value > right_value ? -1 : 1;
        }
    }
    int track_order = strcmp(left->track->track_id, right->track->track_id);
    if (track_order != 0) {
        return track_order;
    }
    if (left->cue->start_ms != right->cue->start_ms) {
        return left->cue->start_ms < right->cue->start_ms ? -1 : 1;
    }
    if (left->cue->end_ms != right->cue->end_ms) {
        return left->cue->end_ms < right->cue->end_ms ? -1 : 1;
    }
    return 0;
}

void srch_default_spec(FilterSpec *spec) {
    memset(spec, 0, sizeof(FilterSpec));
    spec->min_conf = MIN_CONF;
    spec->max_conf = MAX_CONF;
    spec->min_duration = 0;
    snprintf(spec->sort_key, sizeof(spec->sort_key), "%s", "conf");
    snprintf(spec->order, sizeof(spec->order), "%s", "desc");
    spec->limit = 1000;
}

StatusCode srch_select(Registry *reg, const FilterSpec *spec, int *matched, CueRef *rows) {
    CueRef all[MAX_TOTAL_CUES];
    int total = reg_all_cues(reg, all);
    int kept = 0;
    int total_match = 0;
    for (int index = 0; index < total; ++index) {
        CueRef row = all[index];
        if (spec->has_track && strcmp(row.track->track_id, spec->track) != 0) {
            continue;
        }
        if (spec->has_lang && strcmp(row.track->lang, spec->lang) != 0) {
            continue;
        }
        if (spec->has_color && strcmp(row.cue->color, spec->color) != 0) {
            continue;
        }
        if (row.cue->confidence < spec->min_conf ||
            row.cue->confidence > spec->max_conf) {
            continue;
        }
        if (dom_duration(row.cue) < spec->min_duration) {
            continue;
        }
        total_match += 1;
        rows[kept] = row;
        kept += 1;
    }
    active_spec = spec;
    qsort(rows, (size_t)kept, sizeof(CueRef), compare_rows);
    active_spec = NULL;
    *matched = total_match;
    return ST_OK;
}

static int compare_tracks(const void *left_raw, const void *right_raw) {
    const Track *left = *(const Track *const *)left_raw;
    const Track *right = *(const Track *const *)right_raw;
    int left_avg = dom_avg_conf(left);
    int right_avg = dom_avg_conf(right);
    if (left_avg != right_avg) {
        return left_avg > right_avg ? -1 : 1;
    }
    if (left->cue_count != right->cue_count) {
        return left->cue_count > right->cue_count ? -1 : 1;
    }
    return strcmp(left->track_id, right->track_id);
}

int srch_rank_tracks(Registry *reg, int top, Track **out) {
    Track *all[MAX_TRACKS];
    int total = reg_all_tracks(reg, all);
    int kept = 0;
    for (int index = 0; index < total; ++index) {
        if (all[index]->cue_count > 0) {
            out[kept] = all[index];
            kept += 1;
        }
    }
    qsort(out, (size_t)kept, sizeof(Track *), compare_tracks);
    if (kept > top) {
        kept = top;
    }
    return kept;
}

int64_t srch_duration_total(const CueRef *rows, int count) {
    int64_t total = 0;
    for (int index = 0; index < count; ++index) {
        total += dom_duration(rows[index].cue);
    }
    return total;
}
