#include "common.h"

static const char *const FIELD_NAMES[3] = {"hex", "role", "note"};

static int parse_index(const char *text, int *out) {
    int64_t value = 0;
    if (!lex_parse_uint(text, 1, MAX_COLORS, &value)) return 0;
    *out = (int)value;
    return 1;
}

StatusCode ops_create(OperationEngine *engine, const Options *opts, char out[96]) {
    static const char *req[] = {"id", "name", "category", "layout"};
    if (!lex_check_keys(opts, req, 4, NULL, 0)) return ST_BAD_ARG;
    char pid[16], name[20];
    if (!lex_parse_word(lex_opt(opts, "id"), MAX_ID, pid, sizeof(pid))) return ST_BAD_ARG;
    if (!lex_parse_word(lex_opt(opts, "name"), MAX_NAME, name, sizeof(name))) return ST_BAD_ARG;
    const char *category = lex_opt(opts, "category");
    const char *layout = lex_opt(opts, "layout");
    if (!lex_parse_enum(category, DOM_CATEGORIES, 5) ||
        !lex_parse_enum(layout, DOM_LAYOUTS, 3)) return ST_BAD_ARG;
    if (reg_has(engine->registry, pid)) return ST_DUP_ID;
    Palette palette;
    dom_make_palette(pid, name, category, layout, &palette);
    if (!reg_add(engine->registry, &palette)) return ST_BAD_ARG;
    jrn_attach(engine->journal, pid);
    snprintf(out, 96, "OK CREATE %s", pid);
    return ST_OK;
}

StatusCode ops_add(OperationEngine *engine, const Options *opts, char out[96]) {
    static const char *req[] = {"id", "hex", "role"};
    static const char *opt[] = {"note"};
    if (!lex_check_keys(opts, req, 3, opt, 1)) return ST_BAD_ARG;
    char pid[16], hex[8], role[16], note[32];
    if (!lex_parse_word(lex_opt(opts, "id"), MAX_ID, pid, sizeof(pid))) return ST_BAD_ARG;
    if (!lex_parse_hex(lex_opt(opts, "hex"), hex)) return ST_BAD_ARG;
    if (!lex_parse_enum(lex_opt(opts, "role"), DOM_ROLES, 3)) return ST_BAD_ARG;
    snprintf(role, sizeof(role), "%s", lex_opt(opts, "role"));
    const char *note_text = lex_opt(opts, "note");
    if (note_text == NULL) note_text = "-";
    if (!lex_parse_word(note_text, MAX_NOTE, note, sizeof(note))) return ST_BAD_ARG;
    Palette *palette = reg_get(engine->registry, pid);
    if (palette == NULL) return ST_NOT_FOUND;
    if (palette->count >= MAX_COLORS) return ST_LIMIT;
    dom_make_color(hex, role, note, &palette->colors[palette->count]);
    palette->count++;
    jrn_record(engine->journal, pid, palette->colors, palette->count);
    snprintf(out, 96, "OK ADD %s %d %s", pid, palette->count, hex);
    return ST_OK;
}

StatusCode ops_update(OperationEngine *engine, const Options *opts, char out[96]) {
    static const char *req[] = {"id", "idx", "field", "value"};
    if (!lex_check_keys(opts, req, 4, NULL, 0)) return ST_BAD_ARG;
    char pid[16];
    int idx = 0;
    if (!lex_parse_word(lex_opt(opts, "id"), MAX_ID, pid, sizeof(pid))) return ST_BAD_ARG;
    if (!parse_index(lex_opt(opts, "idx"), &idx)) return ST_BAD_ARG;
    const char *field = lex_opt(opts, "field");
    if (!lex_parse_enum(field, FIELD_NAMES, 3)) return ST_BAD_ARG;
    Palette *palette = reg_get(engine->registry, pid);
    if (palette == NULL) return ST_NOT_FOUND;
    if (idx > palette->count) return ST_RANGE;
    Color *old = &palette->colors[idx - 1];
    if (strcmp(field, "hex") == 0) {
        char hex[8];
        if (!lex_parse_hex(lex_opt(opts, "value"), hex)) return ST_BAD_ARG;
        dom_make_color(hex, old->role, old->note, old);
    } else if (strcmp(field, "role") == 0) {
        const char *role = lex_opt(opts, "value");
        if (!lex_parse_enum(role, DOM_ROLES, 3)) return ST_BAD_ARG;
        snprintf(old->role, sizeof(old->role), "%s", role);
    } else {
        char note[32];
        if (!lex_parse_word(lex_opt(opts, "value"), MAX_NOTE, note, sizeof(note))) return ST_BAD_ARG;
        snprintf(old->note, sizeof(old->note), "%s", note);
    }
    jrn_record(engine->journal, pid, palette->colors, palette->count);
    snprintf(out, 96, "OK UPDATE %s %d %s", pid, idx, field);
    return ST_OK;
}

StatusCode ops_remove(OperationEngine *engine, const Options *opts, char out[96]) {
    static const char *req[] = {"id", "idx"};
    if (!lex_check_keys(opts, req, 2, NULL, 0)) return ST_BAD_ARG;
    char pid[16];
    int idx = 0;
    if (!lex_parse_word(lex_opt(opts, "id"), MAX_ID, pid, sizeof(pid))) return ST_BAD_ARG;
    if (!parse_index(lex_opt(opts, "idx"), &idx)) return ST_BAD_ARG;
    Palette *palette = reg_get(engine->registry, pid);
    if (palette == NULL) return ST_NOT_FOUND;
    if (idx > palette->count) return ST_RANGE;
    char hex[8];
    snprintf(hex, sizeof(hex), "%s", palette->colors[idx - 1].hex);
    for (int i = idx - 1; i < palette->count - 1; i++) {
        palette->colors[i] = palette->colors[i + 1];
    }
    palette->count--;
    jrn_record(engine->journal, pid, palette->colors, palette->count);
    snprintf(out, 96, "OK REMOVE %s %d %s", pid, idx, hex);
    return ST_OK;
}

StatusCode ops_reorder(OperationEngine *engine, const Options *opts, char out[96]) {
    static const char *req[] = {"id", "from", "to"};
    if (!lex_check_keys(opts, req, 3, NULL, 0)) return ST_BAD_ARG;
    char pid[16];
    int source = 0;
    int target = 0;
    if (!lex_parse_word(lex_opt(opts, "id"), MAX_ID, pid, sizeof(pid))) return ST_BAD_ARG;
    if (!parse_index(lex_opt(opts, "from"), &source)) return ST_BAD_ARG;
    if (!parse_index(lex_opt(opts, "to"), &target)) return ST_BAD_ARG;
    Palette *palette = reg_get(engine->registry, pid);
    if (palette == NULL) return ST_NOT_FOUND;
    if (source > palette->count || target > palette->count) return ST_RANGE;
    Color swatch = palette->colors[source - 1];
    for (int i = source - 1; i < palette->count - 1; i++) {
        palette->colors[i] = palette->colors[i + 1];
    }
    for (int i = palette->count - 1; i > target - 1; i--) {
        palette->colors[i] = palette->colors[i - 1];
    }
    palette->colors[target - 1] = swatch;
    jrn_record(engine->journal, pid, palette->colors, palette->count);
    snprintf(out, 96, "OK REORDER %s %d %d", pid, source, target);
    return ST_OK;
}

StatusCode ops_rollback(OperationEngine *engine, const Options *opts, char out[96]) {
    static const char *req[] = {"id", "steps"};
    if (!lex_check_keys(opts, req, 2, NULL, 0)) return ST_BAD_ARG;
    char pid[16];
    int steps = 0;
    if (!lex_parse_word(lex_opt(opts, "id"), MAX_ID, pid, sizeof(pid))) return ST_BAD_ARG;
    int64_t parsed = 0;
    if (!lex_parse_uint(lex_opt(opts, "steps"), 1, 1000, &parsed)) return ST_BAD_ARG;
    steps = (int)parsed;
    Palette *palette = reg_get(engine->registry, pid);
    if (palette == NULL) return ST_NOT_FOUND;
    Color state[MAX_COLORS];
    int count = 0;
    if (!jrn_rollback(engine->journal, pid, steps, state, &count)) return ST_RANGE;
    dom_copy_colors(palette->colors, state, count);
    palette->count = count;
    snprintf(out, 96, "OK ROLLBACK %s %d %d", pid, steps, count);
    return ST_OK;
}
