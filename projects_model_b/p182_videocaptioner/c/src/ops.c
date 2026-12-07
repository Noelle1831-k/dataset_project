#include "common.h"

static const char *COLORS[] = {"WHITE", "YELLOW", "CYAN", "GREEN", "MAGENTA"};
static const char *SORTS[] = {"conf", "start", "end", "track"};
static const char *ORDERS[] = {"asc", "desc"};

static bool known_key(const char *key, const char *const *list, int count) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(key, list[index]) == 0) {
            return true;
        }
    }
    return false;
}

static bool shape_ok(const ParsedLine *line, const char *const *required, int required_count,
                     const char *const *optional, int optional_count) {
    for (int index = 0; index < line->count; ++index) {
        bool allowed = known_key(line->keys[index], required, required_count) ||
                       known_key(line->keys[index], optional, optional_count);
        if (!allowed) {
            return false;
        }
    }
    for (int index = 0; index < required_count; ++index) {
        if (!lex_has(line, required[index])) {
            return false;
        }
    }
    return true;
}

StatusCode ops_register(Registry *reg, Journal *journal, const ParsedLine *line) {
    static const char *required[] = {"id", "lang", "duration_ms"};
    if (!shape_ok(line, required, 3, NULL, 0)) {
        return ST_BAD_ARG;
    }
    char track_id[26];
    char lang[6];
    int64_t duration = 0;
    StatusCode status = lex_id(lex_value(line, "id"), track_id, sizeof(track_id));
    if (status == ST_OK) {
        status = lex_lang(lex_value(line, "lang"), lang, sizeof(lang));
    }
    if (status == ST_OK) {
        status = lex_int(lex_value(line, "duration_ms"), 1, MAX_DURATION_MS, &duration);
    }
    Track *track = NULL;
    if (status == ST_OK) {
        status = reg_add_track(reg, track_id, lang, duration, &track);
    }
    if (status == ST_OK) {
        status = jrn_record(journal, JRN_REGISTER, track_id, NULL, NULL);
    }
    if (status == ST_OK) {
        printf("OK REGISTER track=%s lang=%s duration_ms=%" PRId64 " order=%d\n",
               track->track_id, track->lang, track->duration_ms, track->order);
    }
    return status;
}

StatusCode ops_caption(Registry *reg, Journal *journal, const ParsedLine *line) {
    static const char *required[] = {
        "track", "start", "end", "text", "size", "color", "confidence"
    };
    if (!shape_ok(line, required, 7, NULL, 0)) {
        return ST_BAD_ARG;
    }
    char track_id[26];
    char text[52];
    char color[12];
    int64_t start = 0;
    int64_t end = 0;
    int64_t size = 0;
    int64_t confidence = 0;
    StatusCode status = lex_id(lex_value(line, "track"), track_id, sizeof(track_id));
    if (status == ST_OK) {
        status = lex_int(lex_value(line, "start"), 0, MAX_DURATION_MS - 1, &start);
    }
    if (status == ST_OK) {
        status = lex_int(lex_value(line, "end"), 1, MAX_DURATION_MS, &end);
    }
    if (status == ST_OK) {
        status = lex_text(lex_value(line, "text"), text, sizeof(text));
    }
    if (status == ST_OK) {
        status = lex_int(lex_value(line, "size"), MIN_SIZE, MAX_SIZE, &size);
    }
    if (status == ST_OK) {
        status = lex_choice(lex_value(line, "color"), COLORS, 5);
        if (status == ST_OK) {
            snprintf(color, sizeof(color), "%s", lex_value(line, "color"));
        }
    }
    if (status == ST_OK) {
        status = lex_int(lex_value(line, "confidence"), MIN_CONF, MAX_CONF, &confidence);
    }
    Track *track = NULL;
    if (status == ST_OK) {
        track = reg_find(reg, track_id);
        if (track == NULL) {
            status = ST_NOT_FOUND;
        }
    }
    if (status == ST_OK && (end <= start || end > track->duration_ms)) {
        status = ST_BAD_ARG;
    }
    Cue cue;
    if (status == ST_OK) {
        cue = dom_make_cue(start, end, text, (int)size, color, (int)confidence);
        status = reg_add_cue(reg, track_id, &cue, &track);
    }
    if (status == ST_OK) {
        status = jrn_record(journal, JRN_CAPTION, track_id, &cue, NULL);
    }
    if (status == ST_OK) {
        printf("OK CAPTION track=%s start=%" PRId64 " end=%" PRId64
               " conf=%d cues=%d\n",
               track_id, start, end, (int)confidence, track->cue_count);
    }
    return status;
}

StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *line) {
    static const char *required[] = {"track", "start"};
    static const char *optional[] = {"end", "text", "size", "color", "confidence"};
    if (!shape_ok(line, required, 2, optional, 5)) {
        return ST_BAD_ARG;
    }
    bool changed = false;
    for (int index = 0; index < 5; ++index) {
        if (lex_has(line, optional[index])) {
            changed = true;
        }
    }
    if (!changed) {
        return ST_BAD_ARG;
    }
    char track_id[26];
    int64_t start = 0;
    StatusCode status = lex_id(lex_value(line, "track"), track_id, sizeof(track_id));
    if (status == ST_OK) {
        status = lex_int(lex_value(line, "start"), 0, MAX_DURATION_MS - 1, &start);
    }
    Track *track = NULL;
    if (status == ST_OK) {
        track = reg_find(reg, track_id);
        if (track == NULL) {
            status = ST_NOT_FOUND;
        }
    }
    int index = -1;
    if (status == ST_OK) {
        index = dom_cue_index(track, start);
        if (index < 0) {
            status = ST_NOT_FOUND;
        }
    }
    if (status != ST_OK) {
        return status;
    }
    Cue previous = *track->cues[index];
    Cue replacement = previous;
    int64_t end = previous.end_ms;
    if (lex_has(line, "end")) {
        status = lex_int(lex_value(line, "end"), 1, MAX_DURATION_MS, &end);
        if (status == ST_OK && (end <= start || end > track->duration_ms)) {
            status = ST_BAD_ARG;
        }
    }
    if (status == ST_OK && lex_has(line, "text")) {
        status = lex_text(lex_value(line, "text"), replacement.text,
                          sizeof(replacement.text));
    }
    if (status == ST_OK && lex_has(line, "size")) {
        int64_t size = 0;
        status = lex_int(lex_value(line, "size"), MIN_SIZE, MAX_SIZE, &size);
        replacement.size = (int)size;
    }
    if (status == ST_OK && lex_has(line, "color")) {
        status = lex_choice(lex_value(line, "color"), COLORS, 5);
        if (status == ST_OK) {
            snprintf(replacement.color, sizeof(replacement.color), "%s",
                     lex_value(line, "color"));
        }
    }
    if (status == ST_OK && lex_has(line, "confidence")) {
        int64_t confidence = 0;
        status = lex_int(lex_value(line, "confidence"), MIN_CONF, MAX_CONF, &confidence);
        replacement.confidence = (int)confidence;
    }
    replacement.end_ms = end;
    if (status == ST_OK) {
        status = reg_put_cue(track, &replacement);
    }
    if (status == ST_OK) {
        status = jrn_record(journal, JRN_UPDATE, track_id, NULL, &previous);
    }
    if (status == ST_OK) {
        printf("OK UPDATE track=%s start=%" PRId64 " end=%" PRId64
               " conf=%d cues=%d\n",
               track_id, start, end, replacement.confidence, track->cue_count);
    }
    return status;
}

StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *line) {
    static const char *required[] = {"track", "start"};
    if (!shape_ok(line, required, 2, NULL, 0)) {
        return ST_BAD_ARG;
    }
    char track_id[26];
    int64_t start = 0;
    StatusCode status = lex_id(lex_value(line, "track"), track_id, sizeof(track_id));
    if (status == ST_OK) {
        status = lex_int(lex_value(line, "start"), 0, MAX_DURATION_MS - 1, &start);
    }
    Track *track = NULL;
    Cue removed;
    if (status == ST_OK) {
        status = reg_remove_cue(reg, track_id, start, &track, &removed);
    }
    if (status == ST_OK) {
        status = jrn_record(journal, JRN_REMOVE, track_id, &removed, NULL);
    }
    if (status == ST_OK) {
        printf("OK REMOVE track=%s start=%" PRId64 " cues=%d\n",
               track_id, start, track->cue_count);
    }
    return status;
}

StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line) {
    static const char *required[] = {"steps"};
    if (!shape_ok(line, required, 1, NULL, 0)) {
        return ST_BAD_ARG;
    }
    int64_t steps_value = 0;
    StatusCode status = lex_int(lex_value(line, "steps"), 1, 1000000000, &steps_value);
    if (status != ST_OK) {
        return status;
    }
    JournalEntry *entries = NULL;
    int count = 0;
    status = jrn_rewind(journal, (int)steps_value, &entries, &count);
    if (status != ST_OK) {
        return status;
    }
    for (int index = 0; index < count; ++index) {
        JournalEntry *entry = &entries[index];
        if (entry->kind == JRN_REGISTER) {
            reg_remove_track(reg, entry->track_id);
        } else if (entry->kind == JRN_CAPTION) {
            Track *track = NULL;
            Cue removed;
            reg_remove_cue(reg, entry->track_id, entry->cue.start_ms, &track, &removed);
        } else if (entry->kind == JRN_UPDATE) {
            reg_restore_cue(reg, entry->track_id, &entry->previous);
        } else {
            reg_restore_cue(reg, entry->track_id, &entry->cue);
        }
    }
    free(entries);
    printf("OK ROLLBACK steps=%" PRId64 " journal=%d tracks=%d cues=%" PRId64 "\n",
           steps_value, (int)jrn_size(journal), reg->count, reg->total_cues);
    return ST_OK;
}

StatusCode ops_filter(Registry *reg, const ParsedLine *line) {
    static const char *optional[] = {
        "track", "lang", "color", "min_conf", "max_conf",
        "min_duration", "sort", "order", "limit"
    };
    if (!shape_ok(line, NULL, 0, optional, 9)) {
        return ST_BAD_ARG;
    }
    FilterSpec spec;
    srch_default_spec(&spec);
    if (lex_has(line, "track")) {
        spec.has_track = true;
        StatusCode status = lex_id(lex_value(line, "track"), spec.track, sizeof(spec.track));
        if (status != ST_OK) {
            return status;
        }
        if (reg_find(reg, spec.track) == NULL) {
            return ST_NOT_FOUND;
        }
    }
    if (lex_has(line, "lang")) {
        spec.has_lang = true;
        StatusCode status = lex_lang(lex_value(line, "lang"), spec.lang, sizeof(spec.lang));
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(line, "color")) {
        spec.has_color = true;
        if (lex_choice(lex_value(line, "color"), COLORS, 5) != ST_OK) {
            return ST_BAD_ARG;
        }
        snprintf(spec.color, sizeof(spec.color), "%s", lex_value(line, "color"));
    }
    if (lex_has(line, "min_conf")) {
        int64_t value = 0;
        if (lex_int(lex_value(line, "min_conf"), MIN_CONF, MAX_CONF, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec.min_conf = (int)value;
    }
    if (lex_has(line, "max_conf")) {
        int64_t value = 0;
        if (lex_int(lex_value(line, "max_conf"), MIN_CONF, MAX_CONF, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec.max_conf = (int)value;
    }
    if (lex_has(line, "min_duration")) {
        if (lex_int(lex_value(line, "min_duration"), 0, MAX_DURATION_MS,
                    &spec.min_duration) != ST_OK) {
            return ST_BAD_ARG;
        }
    }
    if (lex_has(line, "sort")) {
        if (lex_choice(lex_value(line, "sort"), SORTS, 4) != ST_OK) {
            return ST_BAD_ARG;
        }
        snprintf(spec.sort_key, sizeof(spec.sort_key), "%s", lex_value(line, "sort"));
    }
    if (lex_has(line, "order")) {
        if (lex_choice(lex_value(line, "order"), ORDERS, 2) != ST_OK) {
            return ST_BAD_ARG;
        }
        snprintf(spec.order, sizeof(spec.order), "%s", lex_value(line, "order"));
    }
    if (lex_has(line, "limit")) {
        int64_t value = 0;
        if (lex_int(lex_value(line, "limit"), 1, 1000, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        spec.limit = (int)value;
    }
    if (spec.min_conf > spec.max_conf) {
        return ST_BAD_ARG;
    }
    CueRef rows[MAX_TOTAL_CUES];
    int matched = 0;
    StatusCode status = srch_select(reg, &spec, &matched, rows);
    if (status != ST_OK) {
        return status;
    }
    int shown = matched < spec.limit ? matched : spec.limit;
    printf("OK FILTER matched=%d shown=%d\n", matched, shown);
    char line_buffer[512];
    for (int index = 0; index < shown; ++index) {
        met_cue_line(line_buffer, sizeof(line_buffer), rows[index].track, rows[index].cue);
        printf("%s\n", line_buffer);
    }
    return ST_OK;
}

StatusCode ops_report(Registry *reg, const ParsedLine *line) {
    static const char *optional[] = {"track", "top"};
    if (!shape_ok(line, NULL, 0, optional, 2)) {
        return ST_BAD_ARG;
    }
    if (lex_has(line, "track") && lex_has(line, "top")) {
        return ST_BAD_ARG;
    }
    char line_buffer[512];
    if (lex_has(line, "track")) {
        char track_id[26];
        StatusCode status = lex_id(lex_value(line, "track"), track_id, sizeof(track_id));
        if (status != ST_OK) {
            return status;
        }
        Track *track = reg_find(reg, track_id);
        if (track == NULL) {
            return ST_NOT_FOUND;
        }
        int values[MAX_CUES_PER_TRACK];
        for (int index = 0; index < track->cue_count; ++index) {
            values[index] = track->cues[index]->confidence;
        }
        Aggregate agg = met_aggregate(values, track->cue_count);
        met_track_line(line_buffer, sizeof(line_buffer), track, &agg);
        printf("%s\n", line_buffer);
        for (int index = 0; index < track->cue_count; ++index) {
            met_cue_line(line_buffer, sizeof(line_buffer), track, track->cues[index]);
            printf("%s\n", line_buffer);
        }
        return ST_OK;
    }
    int top = 5;
    if (lex_has(line, "top")) {
        int64_t value = 0;
        if (lex_int(lex_value(line, "top"), 1, 10, &value) != ST_OK) {
            return ST_BAD_ARG;
        }
        top = (int)value;
    }
    CueRef all[MAX_TOTAL_CUES];
    int total = reg_all_cues(reg, all);
    int values[MAX_TOTAL_CUES];
    for (int index = 0; index < total; ++index) {
        values[index] = all[index].cue->confidence;
    }
    Aggregate agg = met_aggregate(values, total);
    met_summary_line(line_buffer, sizeof(line_buffer), reg->count, total,
                     srch_duration_total(all, total), &agg);
    printf("%s\n", line_buffer);
    Track *ranked[10];
    int ranked_count = srch_rank_tracks(reg, top, ranked);
    for (int index = 0; index < ranked_count; ++index) {
        met_rank_line(line_buffer, sizeof(line_buffer), index + 1, ranked[index]);
        printf("%s\n", line_buffer);
    }
    return ST_OK;
}
