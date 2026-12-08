#include "common.h"

typedef struct {
    int low;
    int high;
} Bounds;

typedef struct {
    Color color;
    int value;
} Ranked;

static const char *FILTER_KEYS[] = {
    "min_sat", "max_sat", "min_light", "max_light",
    "min_contrast", "max_contrast", "min_hue", "max_hue"
};
static const char *RANK_KEYS[] = {"metric", "limit"};

static StatusCode get_bounds(const Args *args, const char *lower_key, const char *upper_key,
                             int low, int high, Bounds *out) {
    const char *lower_text = args_get(args, lower_key);
    const char *upper_text = args_get(args, upper_key);
    StatusCode status;
    out->low = low;
    out->high = high;
    if (lower_text != NULL) {
        status = lex_range(lower_text, low, high, &out->low);
        if (status != ST_OK) return status;
    }
    if (upper_text != NULL) {
        status = lex_range(upper_text, low, high, &out->high);
        if (status != ST_OK) return status;
    }
    return out->low > out->high ? ST_RANGE : ST_OK;
}

static int compare_id_pointer(const void *left, const void *right) {
    const char *a = *(const char *const *)left;
    const char *b = *(const char *const *)right;
    return strcmp(a, b);
}

static int compare_ranked(const void *left, const void *right) {
    const Ranked *a = (const Ranked *)left;
    const Ranked *b = (const Ranked *)right;
    if (a->value != b->value) {
        return a->value > b->value ? -1 : 1;
    }
    return strcmp(a->color.id, b->color.id);
}

StatusCode srch_filter(const Color *colors, int count, const Lexed *lexed,
                       char *out, size_t cap) {
    Args args;
    StatusCode status = lex_args(lexed, FILTER_KEYS, 8, &args);
    if (status != ST_OK) return status;
    Bounds sat, light, contrast, hue;
    status = get_bounds(&args, "min_sat", "max_sat", 0, 100, &sat);
    if (status != ST_OK) return status;
    status = get_bounds(&args, "min_light", "max_light", 0, 100, &light);
    if (status != ST_OK) return status;
    status = get_bounds(&args, "min_contrast", "max_contrast", 0, 100, &contrast);
    if (status != ST_OK) return status;
    status = get_bounds(&args, "min_hue", "max_hue", 0, 359, &hue);
    if (status != ST_OK) return status;
    const char *ids[REG_CAP];
    int kept = 0;
    for (int index = 0; index < count; ++index) {
        const Color *color = &colors[index];
        if (color->sat < sat.low || color->sat > sat.high) continue;
        if (color->light < light.low || color->light > light.high) continue;
        if (color->contrast < contrast.low || color->contrast > contrast.high) continue;
        if (color->hue >= hue.low && color->hue <= hue.high) {
            ids[kept] = color->id;
            ++kept;
        }
    }
    qsort(ids, (size_t)kept, sizeof(char *), compare_id_pointer);
    char rendered[OUT_CAP];
    met_render_ids(rendered, sizeof(rendered), ids, kept);
    snprintf(out, cap, "FILTER count=%d ids=%s", kept, rendered);
    return ST_OK;
}

StatusCode srch_leaderboard(const Color *colors, int count, const Lexed *lexed,
                            char *out, size_t cap) {
    Args args;
    StatusCode status = lex_args(lexed, RANK_KEYS, 2, &args);
    if (status != ST_OK) return status;
    const char *metric = args_get(&args, "metric");
    if (metric == NULL) return ST_SYNTAX;
    int limit = 3;
    status = lex_range(args_get(&args, "limit") == NULL ? "3" : args_get(&args, "limit"),
                       1, 20, &limit);
    if (status != ST_OK) return status;
    if (!dom_metric_ok(metric)) return ST_BAD_ARG;
    Ranked ranked[REG_CAP];
    for (int index = 0; index < count; ++index) {
        ranked[index].color = colors[index];
        ranked[index].value = dom_metric_value(&colors[index], metric);
    }
    qsort(ranked, (size_t)count, sizeof(Ranked), compare_ranked);
    int take = limit < count ? limit : count;
    const char *ids[20];
    for (int index = 0; index < take; ++index) {
        ids[index] = ranked[index].color.id;
    }
    char rendered[OUT_CAP];
    met_render_ids(rendered, sizeof(rendered), ids, take);
    snprintf(out, cap, "LEADERBOARD metric=%s top=%s", metric, rendered);
    return ST_OK;
}
