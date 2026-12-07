#include "common.h"

static int64_t metric_value(const Preset *preset, const char *key)
{
    if (strcmp(key, "score") == 0) {
        return dom_score_of(preset);
    }
    if (strcmp(key, "brightness") == 0) {
        return preset->brightness;
    }
    if (strcmp(key, "contrast") == 0) {
        return preset->contrast;
    }
    if (strcmp(key, "saturation") == 0) {
        return preset->saturation;
    }
    return preset->applies;
}

static bool range_key(const char *key)
{
    return strcmp(key, "brightness") == 0 || strcmp(key, "contrast") == 0 ||
           strcmp(key, "saturation") == 0 || strcmp(key, "score") == 0 ||
           strcmp(key, "applies") == 0;
}

static bool known_field(const char *key, bool has_effect)
{
    if (strcmp(key, "key") == 0 || strcmp(key, "min") == 0 || strcmp(key, "max") == 0) {
        return true;
    }
    return has_effect && strcmp(key, "effect") == 0;
}

void srch_select(Registry *reg, const Fields *fields, Outcome *out)
{
    int key_index = lex_key_index(fields, "key");
    int min_index = lex_key_index(fields, "min");
    int max_index = lex_key_index(fields, "max");
    if (key_index < 0 || min_index < 0 || max_index < 0) {
        out->err = "MISSING_ARG";
        return;
    }
    const char *key = fields->values[key_index];
    if (!range_key(key)) {
        out->err = "BAD_KEY";
        return;
    }
    int64_t low = 0;
    int64_t high = 0;
    if (!lex_decode_int(fields->values[min_index], &low) ||
        !lex_decode_int(fields->values[max_index], &high)) {
        out->err = "BAD_INT";
        return;
    }
    if (low > high) {
        out->err = "RANGE";
        return;
    }
    int effect_index = lex_key_index(fields, "effect");
    const char *effect = NULL;
    if (effect_index >= 0) {
        const char *allowed[3] = {"NONE", "BLUR", "SHARPEN"};
        const char *err = lex_decode_word(fields->values[effect_index], allowed, 3, &effect);
        if (err != NULL) {
            out->err = err;
            return;
        }
    }
    for (int index = 0; index < fields->n; index++) {
        if (!known_field(fields->keys[index], effect_index >= 0)) {
            out->err = "BAD_KEY";
            return;
        }
    }
    Preset *ordered[MAX_PRESETS];
    int count = reg_sorted(reg, ordered);
    char line[MAX_LINE_LEN];
    int matches = 0;
    for (int index = 0; index < count; index++) {
        int64_t value = metric_value(ordered[index], key);
        if (value < low || value > high) {
            continue;
        }
        if (effect != NULL && strcmp(ordered[index]->effect, effect) != 0) {
            continue;
        }
        matches++;
    }
    snprintf(line, sizeof(line), "FILTER count=%d", matches);
    app_out_add(out, line);
    for (int index = 0; index < count; index++) {
        int64_t value = metric_value(ordered[index], key);
        if (value < low || value > high) {
            continue;
        }
        if (effect != NULL && strcmp(ordered[index]->effect, effect) != 0) {
            continue;
        }
        char row[MAX_LINE_LEN];
        met_format_match(ordered[index], row, sizeof(row));
        app_out_add(out, row);
    }
}

static int compare_rank(const void *left, const void *right)
{
    const Preset *a = *(const Preset *const *)left;
    const Preset *b = *(const Preset *const *)right;
    int64_t score_a = dom_score_of(a);
    int64_t score_b = dom_score_of(b);
    if (score_a != score_b) {
        return score_a > score_b ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

void srch_rank(Registry *reg, const Fields *fields, Outcome *out)
{
    int n_index = lex_key_index(fields, "n");
    if (n_index < 0) {
        out->err = "MISSING_ARG";
        return;
    }
    int64_t limit = 0;
    const char *err = lex_decode_bounded(fields->values[n_index], 1, 100000, &limit);
    if (err != NULL) {
        out->err = err;
        return;
    }
    if (fields->n != 1) {
        out->err = "BAD_KEY";
        return;
    }
    if (reg_is_empty(reg)) {
        out->err = "EMPTY";
        return;
    }
    Preset *ordered[MAX_PRESETS];
    int count = reg_sorted(reg, ordered);
    qsort(ordered, (size_t)count, sizeof(Preset *), compare_rank);
    int take = (int)limit < count ? (int)limit : count;
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "RANK count=%d", take);
    app_out_add(out, line);
    for (int index = 0; index < take; index++) {
        snprintf(line, sizeof(line), "RANK %d id=%s score=%" PRId64, index + 1,
                 ordered[index]->id, dom_score_of(ordered[index]));
        app_out_add(out, line);
    }
}
