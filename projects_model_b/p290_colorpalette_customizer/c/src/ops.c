#include "common.h"

static const char *REGISTER_KEYS[] = {"id", "hue", "sat", "light", "contrast"};
static const char *ADJUST_KEYS[] = {
    "id", "hue_delta", "sat_delta", "light_delta", "contrast_delta"
};
static const char *REMOVE_KEYS[] = {"id"};
static const char *ROLLBACK_KEYS[] = {"steps"};

static void render_color(char *out, size_t cap, const char *operation, const Color *color) {
    snprintf(out, cap, "OK %s id=%s hue=%d sat=%d light=%d contrast=%d",
             operation, color->id, color->hue, color->sat, color->light, color->contrast);
}

static const char *arg_or(const Args *args, const char *key, const char *fallback) {
    const char *value = args_get(args, key);
    return value == NULL ? fallback : value;
}

StatusCode ops_init(Engine *engine) {
    reg_init(&engine->registry);
    return jrn_init(&engine->journal);
}

StatusCode ops_register(Engine *engine, const Lexed *lexed, char *out, size_t cap) {
    Args args;
    StatusCode status = lex_args(lexed, REGISTER_KEYS, 5, &args);
    if (status != ST_OK) return status;
    status = args_require(&args, REGISTER_KEYS, 4);
    if (status != ST_OK) return status;
    const char *ident = args_get(&args, "id");
    status = dom_validate_id(ident);
    if (status != ST_OK) return status;
    int hue = 0, sat = 0, light = 0, contrast = 0;
    status = lex_range(args_get(&args, "hue"), 0, 359, &hue);
    if (status != ST_OK) return status;
    status = lex_range(args_get(&args, "sat"), 0, 100, &sat);
    if (status != ST_OK) return status;
    status = lex_range(args_get(&args, "light"), 0, 100, &light);
    if (status != ST_OK) return status;
    status = lex_range(arg_or(&args, "contrast", "50"), 0, 100, &contrast);
    if (status != ST_OK) return status;
    if (reg_has(&engine->registry, ident)) return ST_DUPLICATE;
    Color color;
    status = dom_make_color(ident, hue, sat, light, contrast, &color);
    if (status != ST_OK) return status;
    status = jrn_record(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    status = reg_add(&engine->registry, &color);
    if (status != ST_OK) return status;
    render_color(out, cap, "REGISTER", &color);
    return ST_OK;
}

StatusCode ops_adjust(Engine *engine, const Lexed *lexed, char *out, size_t cap) {
    Args args;
    StatusCode status = lex_args(lexed, ADJUST_KEYS, 5, &args);
    if (status != ST_OK) return status;
    status = args_require(&args, ADJUST_KEYS, 1);
    if (status != ST_OK) return status;
    if (args_get(&args, "hue_delta") == NULL && args_get(&args, "sat_delta") == NULL &&
        args_get(&args, "light_delta") == NULL && args_get(&args, "contrast_delta") == NULL) {
        return ST_SYNTAX;
    }
    const char *ident = args_get(&args, "id");
    status = dom_validate_id(ident);
    if (status != ST_OK) return status;
    Color *current = reg_find(&engine->registry, ident);
    if (current == NULL) return ST_NOT_FOUND;
    int hue_delta = 0, sat_delta = 0, light_delta = 0, contrast_delta = 0;
    status = lex_range(arg_or(&args, "hue_delta", "0"), -359, 359, &hue_delta);
    if (status != ST_OK) return status;
    status = lex_range(arg_or(&args, "sat_delta", "0"), -100, 100, &sat_delta);
    if (status != ST_OK) return status;
    status = lex_range(arg_or(&args, "light_delta", "0"), -100, 100, &light_delta);
    if (status != ST_OK) return status;
    status = lex_range(arg_or(&args, "contrast_delta", "0"), -100, 100, &contrast_delta);
    if (status != ST_OK) return status;
    Color updated;
    dom_adjust_color(current, hue_delta, sat_delta, light_delta, contrast_delta, &updated);
    status = jrn_record(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    status = reg_update(&engine->registry, &updated);
    if (status != ST_OK) return status;
    render_color(out, cap, "ADJUST", &updated);
    return ST_OK;
}

StatusCode ops_remove(Engine *engine, const Lexed *lexed, char *out, size_t cap) {
    Args args;
    StatusCode status = lex_args(lexed, REMOVE_KEYS, 1, &args);
    if (status != ST_OK) return status;
    status = args_require(&args, REMOVE_KEYS, 1);
    if (status != ST_OK) return status;
    const char *ident = args_get(&args, "id");
    status = dom_validate_id(ident);
    if (status != ST_OK) return status;
    if (reg_find(&engine->registry, ident) == NULL) return ST_NOT_FOUND;
    status = jrn_record(&engine->journal, &engine->registry);
    if (status != ST_OK) return status;
    status = reg_remove(&engine->registry, ident);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK REMOVE id=%s remaining=%d", ident, reg_count(&engine->registry));
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, const Lexed *lexed, char *out, size_t cap) {
    Args args;
    StatusCode status = lex_args(lexed, ROLLBACK_KEYS, 1, &args);
    if (status != ST_OK) return status;
    int steps = 1;
    status = lex_range(arg_or(&args, "steps", "1"), 1, 1000, &steps);
    if (status != ST_OK) return status;
    status = jrn_rollback(&engine->journal, &engine->registry, steps);
    if (status != ST_OK) return status;
    snprintf(out, cap, "OK ROLLBACK steps=%d history=%d count=%d",
             steps, jrn_depth(&engine->journal), reg_count(&engine->registry));
    return ST_OK;
}
