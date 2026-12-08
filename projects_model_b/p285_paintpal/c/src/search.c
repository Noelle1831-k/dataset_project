#include "common.h"

typedef struct FilterOptions {
    int brush_index;
    int blend_index;
    int min_opacity;
    int max_opacity;
    int sort_index;
    int limit;
} FilterOptions;

static int g_sort_mode = 1;

static int compare_strokes(const void *left, const void *right)
{
    const Stroke *a = *(const Stroke *const *)left;
    const Stroke *b = *(const Stroke *const *)right;

    if (g_sort_mode == 3) {
        if (a->size != b->size) {
            return a->size < b->size ? -1 : 1;
        }
    } else if (g_sort_mode == 2) {
        if (a->sequence != b->sequence) {
            return a->sequence > b->sequence ? -1 : 1;
        }
    } else if (g_sort_mode == 0) {
        return strcmp(a->id, b->id);
    } else {
        if (a->opacity != b->opacity) {
            return a->opacity > b->opacity ? -1 : 1;
        }
    }
    return strcmp(a->id, b->id);
}

static const char *parse_options(char **args, int nargs, FilterOptions *opts)
{
    int seen_brush = 0;
    int seen_blend = 0;
    int seen_min = 0;
    int seen_max = 0;
    int seen_sort = 0;
    int seen_limit = 0;
    int index;

    opts->brush_index = -1;
    opts->blend_index = -1;
    opts->min_opacity = 0;
    opts->max_opacity = PP_MAX_OPACITY;
    opts->sort_index = 1;
    opts->limit = 10;
    if (nargs > PP_MAX_FILTER_ARGS) {
        return PP_ERR_SYNTAX;
    }
    for (index = 0; index < nargs; index++) {
        char *key = NULL;
        char *raw = NULL;
        long long value = 0;
        int choice;

        if (!lex_split_key_value(args[index], &key, &raw)) {
            return PP_ERR_SYNTAX;
        }
        if (strcmp(key, "brush") == 0) {
            if (seen_brush) {
                return PP_ERR_KEY;
            }
            choice = lex_decode_choice(raw, PP_BRUSHES, PP_BRUSH_COUNT);
            if (choice < 0) {
                return PP_ERR_VALUE;
            }
            opts->brush_index = choice;
            seen_brush = 1;
        } else if (strcmp(key, "blend") == 0) {
            if (seen_blend) {
                return PP_ERR_KEY;
            }
            choice = lex_decode_choice(raw, PP_BLENDS, PP_BLEND_COUNT);
            if (choice < 0) {
                return PP_ERR_VALUE;
            }
            opts->blend_index = choice;
            seen_blend = 1;
        } else if (strcmp(key, "sort") == 0) {
            if (seen_sort) {
                return PP_ERR_KEY;
            }
            choice = lex_decode_choice(raw, PP_SORTS, PP_SORT_COUNT);
            if (choice < 0) {
                return PP_ERR_VALUE;
            }
            opts->sort_index = choice;
            seen_sort = 1;
        } else if (strcmp(key, "limit") == 0) {
            if (seen_limit) {
                return PP_ERR_KEY;
            }
            if (!lex_decode_bounded(raw, 0, PP_MAX_LIMIT, &value)) {
                return PP_ERR_VALUE;
            }
            opts->limit = (int)value;
            seen_limit = 1;
        } else if (strcmp(key, "min") == 0) {
            if (seen_min) {
                return PP_ERR_KEY;
            }
            if (!lex_decode_bounded(raw, 0, PP_MAX_OPACITY, &value)) {
                return PP_ERR_VALUE;
            }
            opts->min_opacity = (int)value;
            seen_min = 1;
        } else if (strcmp(key, "max") == 0) {
            if (seen_max) {
                return PP_ERR_KEY;
            }
            if (!lex_decode_bounded(raw, 0, PP_MAX_OPACITY, &value)) {
                return PP_ERR_VALUE;
            }
            opts->max_opacity = (int)value;
            seen_max = 1;
        } else {
            return PP_ERR_KEY;
        }
    }
    if (opts->min_opacity > opts->max_opacity) {
        return PP_ERR_VALUE;
    }
    return NULL;
}

int srch_execute(StrokeSearch *search, char **args, int nargs,
                 char lines[][PP_LINE_CAP], int max_lines)
{
    FilterOptions opts;
    const char *error = NULL;
    Stroke **matched = NULL;
    int capacity = search->registry->count;
    int matched_count = 0;
    int shown;
    int index;
    int line_count = 0;

    error = parse_options(args, nargs, &opts);
    if (error != NULL) {
        if (max_lines > 0) {
            snprintf(lines[0], PP_LINE_CAP, "%s", error);
        }
        return -1;
    }
    if (capacity < 1) {
        capacity = 1;
    }
    matched = (Stroke **)malloc((size_t)capacity * sizeof(Stroke *));
    if (matched == NULL) {
        if (max_lines > 0) {
            snprintf(lines[0], PP_LINE_CAP, "%s", PP_ERR_VALUE);
        }
        return -1;
    }
    for (index = 0; index < search->registry->count; index++) {
        Stroke *row = &search->registry->rows[index];
        int brush_ok = opts.brush_index < 0
            || strcmp(row->brush, PP_BRUSHES[opts.brush_index]) == 0;
        int blend_ok = opts.blend_index < 0
            || strcmp(row->blend, PP_BLENDS[opts.blend_index]) == 0;
        int range_ok = row->opacity >= opts.min_opacity
            && row->opacity <= opts.max_opacity;
        if (brush_ok && blend_ok && range_ok) {
            matched[matched_count] = row;
            matched_count++;
        }
    }
    g_sort_mode = opts.sort_index;
    qsort(matched, (size_t)matched_count, sizeof(Stroke *), compare_strokes);
    shown = opts.limit < matched_count ? opts.limit : matched_count;
    if (line_count < max_lines) {
        snprintf(lines[line_count], PP_LINE_CAP,
                 "FILTER matched=%d shown=%d", matched_count, shown);
        line_count++;
    }
    for (index = 0; index < shown && line_count < max_lines; index++) {
        const Stroke *row = matched[index];
        snprintf(lines[line_count], PP_LINE_CAP,
                 "ROW id=%s brush=%s size=%d opacity=%d blend=%s",
                 row->id, row->brush, row->size, row->opacity, row->blend);
        line_count++;
    }
    free(matched);
    return line_count;
}
