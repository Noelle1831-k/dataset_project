#include "common.h"

static bool progression_has(const Track *track, int quality_index) {
    for (int i = 0; i < track->length; ++i) {
        if (dom_quality_index(track->chords[i].quality) == quality_index) {
            return true;
        }
    }
    return false;
}

static int64_t track_field(const Track *track, const char *field) {
    if (strcmp(field, "length") == 0) {
        return track->length;
    }
    if (strcmp(field, "tension") == 0) {
        return track->tension;
    }
    if (strcmp(field, "complexity") == 0) {
        return track->complexity;
    }
    return track->density;
}

static int compare_tracks(const Track *left, const Track *right,
                          const char *field, int descending) {
    int cmp;
    int64_t a;
    int64_t b;
    if (strcmp(field, "id") == 0) {
        cmp = strcmp(left->ident, right->ident);
        return descending ? -cmp : cmp;
    }
    a = track_field(left, field);
    b = track_field(right, field);
    if (a != b) {
        if (descending) {
            return a > b ? -1 : 1;
        }
        return a < b ? -1 : 1;
    }
    return strcmp(left->ident, right->ident);
}

StatusCode srch_filter(const Registry *reg, const ParsedLine *parsed) {
    StatusCode status;
    static const char *ALLOWED[] = {
        "id", "key", "mode", "quality", "min_len", "max_len", "sort", "order", "top"
    };
    const char *sort_field;
    const char *order;
    char filter_key_buffer[NOTE_CAP];
    const char *filter_key = NULL;
    const char *mode = NULL;
    const char *quality = NULL;
    const char *ident = NULL;
    int64_t low = 1;
    int64_t high = 16;
    int64_t top = -1;
    int descending;
    int quality_index = -1;
    const Track *selected[MAX_TRACKS];
    int selected_count = 0;
    status = lex_reject_unknown(parsed, ALLOWED, 9);
    if (status != ST_OK) {
        return status;
    }
    if (lex_has(parsed, "key")) {
        Note note;
        status = dom_decode_note(lex_value(parsed, "key"), &note);
        if (status != ST_OK) {
            return ST_BAD_ARG;
        }
        strcpy(filter_key_buffer, note.name);
        filter_key = filter_key_buffer;
    }
    if (lex_has(parsed, "mode")) {
        mode = lex_value(parsed, "mode");
        if (strcmp(mode, "major") != 0 && strcmp(mode, "minor") != 0) {
            return ST_BAD_ARG;
        }
    }
    if (lex_has(parsed, "quality")) {
        quality = lex_value(parsed, "quality");
        quality_index = dom_quality_index(quality);
        if (quality_index < 0) {
            return ST_BAD_ARG;
        }
    }
    if (lex_has(parsed, "min_len")) {
        status = lex_parse_int64(lex_value(parsed, "min_len"), 1, 16, &low);
        if (status != ST_OK) {
            return status;
        }
    }
    if (lex_has(parsed, "max_len")) {
        status = lex_parse_int64(lex_value(parsed, "max_len"), 1, 16, &high);
        if (status != ST_OK) {
            return status;
        }
    }
    if (low > high) {
        return ST_BAD_ARG;
    }
    sort_field = lex_has(parsed, "sort") ? lex_value(parsed, "sort") : "id";
    if (strcmp(sort_field, "id") != 0 && strcmp(sort_field, "length") != 0 &&
        strcmp(sort_field, "tension") != 0 && strcmp(sort_field, "complexity") != 0 &&
        strcmp(sort_field, "density") != 0) {
        return ST_BAD_ARG;
    }
    order = lex_has(parsed, "order") ? lex_value(parsed, "order") : "asc";
    if (strcmp(order, "asc") != 0 && strcmp(order, "desc") != 0) {
        return ST_BAD_ARG;
    }
    descending = strcmp(order, "desc") == 0;
    if (lex_has(parsed, "top")) {
        status = lex_parse_int64(lex_value(parsed, "top"), 0, 64, &top);
        if (status != ST_OK) {
            return status;
        }
    }
    ident = lex_has(parsed, "id") ? lex_value(parsed, "id") : NULL;
    for (int i = 0; i < reg->count; ++i) {
        const Track *track = &reg->tracks[i];
        if (ident != NULL && strcmp(track->ident, ident) != 0) {
            continue;
        }
        if (filter_key != NULL && strcmp(track->key, filter_key) != 0) {
            continue;
        }
        if (mode != NULL && strcmp(track->mode, mode) != 0) {
            continue;
        }
        if (quality_index >= 0 && !progression_has(track, quality_index)) {
            continue;
        }
        if (track->length < low || track->length > high) {
            continue;
        }
        selected[selected_count++] = track;
    }
    for (int i = 1; i < selected_count; ++i) {
        const Track *value = selected[i];
        int j = i - 1;
        while (j >= 0 && compare_tracks(selected[j], value, sort_field, descending) > 0) {
            selected[j + 1] = selected[j];
            j -= 1;
        }
        selected[j + 1] = value;
    }
    if (top >= 0 && (int64_t)selected_count > top) {
        selected_count = (int)top;
    }
    for (int i = 0; i < selected_count; ++i) {
        met_print_track(selected[i]);
    }
    printf("RESULT count=%d\n", selected_count);
    return ST_OK;
}
