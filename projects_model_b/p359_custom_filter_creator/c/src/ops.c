#include "common.h"

static const char *field_value(const Fields *fields, const char *key)
{
    int index = lex_key_index(fields, key);
    if (index < 0) {
        return NULL;
    }
    return fields->values[index];
}

static bool field_present(const Fields *fields, const char *key)
{
    return lex_key_index(fields, key) >= 0;
}

void app_out_add(Outcome *out, const char *text)
{
    if (out->n_lines >= MAX_LINES) {
        return;
    }
    snprintf(out->lines[out->n_lines], MAX_LINE_LEN, "%s", text);
    out->n_lines += 1;
}

void ops_create(Registry *reg, Journal *journal, const Fields *fields, Outcome *out)
{
    if (!field_present(fields, "id")) {
        out->err = "MISSING_ARG";
        return;
    }
    const char *preset_id = field_value(fields, "id");
    if (!dom_valid_id(preset_id)) {
        out->err = "BAD_VALUE";
        return;
    }
    if (reg_has(reg, preset_id)) {
        out->err = "EXISTS";
        return;
    }
    const char *name = field_present(fields, "name") ? field_value(fields, "name") : "unnamed";
    if (name[0] == '\0' || strlen(name) > MAX_NAME_LEN) {
        out->err = "BAD_VALUE";
        return;
    }
    for (int index = 0; index < fields->n; index++) {
        if (strcmp(fields->keys[index], "id") != 0 && strcmp(fields->keys[index], "name") != 0) {
            out->err = "BAD_KEY";
            return;
        }
    }
    Preset preset;
    dom_build(&preset, preset_id, name);
    jrn_capture(journal, reg);
    reg_add(reg, &preset);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK CREATE id=%s", preset_id);
    app_out_add(out, line);
}

void ops_set_param(Registry *reg, Journal *journal, const Fields *fields, Outcome *out)
{
    if (!field_present(fields, "id") || !field_present(fields, "key") || !field_present(fields, "value")) {
        out->err = "MISSING_ARG";
        return;
    }
    const char *preset_id = field_value(fields, "id");
    const char *key = field_value(fields, "key");
    const char *raw = field_value(fields, "value");
    Preset *preset = reg_find(reg, preset_id);
    if (preset == NULL) {
        out->err = "NOT_FOUND";
        return;
    }
    char line[MAX_LINE_LEN];
    if (dom_valid_param(key)) {
        int64_t value = 0;
        const char *err = lex_decode_bounded(raw, -100, 100, &value);
        if (err != NULL) {
            out->err = err;
            return;
        }
        jrn_capture(journal, reg);
        if (strcmp(key, "brightness") == 0) {
            preset->brightness = value;
        } else if (strcmp(key, "contrast") == 0) {
            preset->contrast = value;
        } else {
            preset->saturation = value;
        }
        snprintf(line, sizeof(line), "OK SET id=%s key=%s value=%" PRId64, preset_id, key, value);
        app_out_add(out, line);
        return;
    }
    if (strcmp(key, "effect") == 0) {
        const char *allowed[3] = {"NONE", "BLUR", "SHARPEN"};
        const char *effect = NULL;
        const char *err = lex_decode_word(raw, allowed, 3, &effect);
        if (err != NULL) {
            out->err = err;
            return;
        }
        if (strcmp(effect, preset->effect) == 0) {
            snprintf(line, sizeof(line), "OK SET id=%s key=effect value=%s", preset_id, effect);
            app_out_add(out, line);
            return;
        }
        char old_effect[16];
        snprintf(old_effect, sizeof(old_effect), "%s", preset->effect);
        jrn_capture(journal, reg);
        snprintf(preset->effect, sizeof(preset->effect), "%s", effect);
        reg_retag(reg, preset->effect, old_effect);
        snprintf(line, sizeof(line), "OK SET id=%s key=effect value=%s", preset_id, effect);
        app_out_add(out, line);
        return;
    }
    out->err = "BAD_KEY";
}

void ops_apply_pixel(Registry *reg, Journal *journal, const Fields *fields, Outcome *out)
{
    if (!field_present(fields, "id") || !field_present(fields, "px")) {
        out->err = "MISSING_ARG";
        return;
    }
    const char *preset_id = field_value(fields, "id");
    const char *raw = field_value(fields, "px");
    Preset *preset = reg_find(reg, preset_id);
    if (preset == NULL) {
        out->err = "NOT_FOUND";
        return;
    }
    int64_t px = 0;
    const char *err = lex_decode_bounded(raw, 0, 255, &px);
    if (err != NULL) {
        out->err = err;
        return;
    }
    jrn_capture(journal, reg);
    preset->applies += 1;
    int64_t result = dom_transform_pixel(preset, px);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "APPLY id=%s out=%" PRId64 " score=%" PRId64,
             preset_id, result, dom_score_of(preset));
    app_out_add(out, line);
}

void ops_remove(Registry *reg, Journal *journal, const Fields *fields, Outcome *out)
{
    if (!field_present(fields, "id")) {
        out->err = "MISSING_ARG";
        return;
    }
    const char *preset_id = field_value(fields, "id");
    if (!reg_has(reg, preset_id)) {
        out->err = "NOT_FOUND";
        return;
    }
    jrn_capture(journal, reg);
    reg_remove(reg, preset_id);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK REMOVE id=%s", preset_id);
    app_out_add(out, line);
}

void ops_inspect(Registry *reg, const Fields *fields, Outcome *out)
{
    if (!field_present(fields, "id")) {
        out->err = "MISSING_ARG";
        return;
    }
    const char *preset_id = field_value(fields, "id");
    Preset *preset = reg_find(reg, preset_id);
    if (preset == NULL) {
        out->err = "NOT_FOUND";
        return;
    }
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line),
             "INSPECT id=%s name=%s brightness=%" PRId64 " contrast=%" PRId64
             " saturation=%" PRId64 " effect=%s score=%" PRId64 " applies=%" PRId64,
             preset->id, preset->name, preset->brightness, preset->contrast,
             preset->saturation, preset->effect, dom_score_of(preset), preset->applies);
    app_out_add(out, line);
}

void ops_rollback(Registry *reg, Journal *journal, const Fields *fields, Outcome *out)
{
    if (!field_present(fields, "steps")) {
        out->err = "MISSING_ARG";
        return;
    }
    int64_t steps = 0;
    const char *err = lex_decode_bounded(field_value(fields, "steps"), 0, 100000, &steps);
    if (err != NULL) {
        out->err = err;
        return;
    }
    int64_t undone = jrn_rollback(journal, steps, reg);
    char line[MAX_LINE_LEN];
    snprintf(line, sizeof(line), "OK ROLLBACK steps=%" PRId64, undone);
    app_out_add(out, line);
}
