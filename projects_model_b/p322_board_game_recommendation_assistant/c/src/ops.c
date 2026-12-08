#include "common.h"

static const char *const PATCH_ALLOWED[] = {
    "id", "name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"};
static const char *const PATCH_FIELDS[] = {
    "name", "min_players", "max_players", "minutes", "complexity", "rating", "themes"};

static bool ops_capture(OperationEngine *engine, Error *err) {
    return jrn_capture(&engine->journal, &engine->registry, engine->has_pref, &engine->pref, err);
}

void ops_init(OperationEngine *engine) {
    memset(engine, 0, sizeof(*engine));
    reg_init(&engine->registry);
    jrn_init(&engine->journal);
}

bool ops_register(OperationEngine *engine, const LexLine *line, Game *out, Error *err) {
    Game game;
    if (!dom_build_game(line, &game, err)) return false;
    if (reg_contains(&engine->registry, game.id)) {
        err_set(err, "EXISTS", game.id);
        return false;
    }
    if (engine->registry.count >= REG_MAX_GAMES) {
        err_set(err, "BAD_ARG", "capacity");
        return false;
    }
    if (!ops_capture(engine, err)) return false;
    if (!reg_add(&engine->registry, &game, err)) return false;
    *out = game;
    return true;
}

bool ops_update(OperationEngine *engine, const LexLine *line, UpdateOutcome *out, Error *err) {
    if (!lex_ensure_allowed(line, PATCH_ALLOWED, sizeof(PATCH_ALLOWED) / sizeof(PATCH_ALLOWED[0]), err))
        return false;
    static const char *const required[] = {"id"};
    if (!lex_ensure_required(line, required, 1, err)) return false;
    bool any_patch = false;
    int changed = 0;
    for (size_t index = 0; index < sizeof(PATCH_FIELDS) / sizeof(PATCH_FIELDS[0]); ++index) {
        if (lex_has(line, PATCH_FIELDS[index])) {
            any_patch = true;
            ++changed;
        }
    }
    if (!any_patch) {
        err_set(err, "MISSING", "field");
        return false;
    }
    const Game *old = reg_find(&engine->registry, lex_arg(line, "id"));
    if (old == NULL) {
        err_set(err, "NOT_FOUND", lex_arg(line, "id"));
        return false;
    }
    Game fresh;
    if (!dom_apply_patch(old, line, &fresh, err)) return false;
    if (!ops_capture(engine, err)) return false;
    if (!reg_replace(&engine->registry, &fresh, err)) return false;
    out->changed = changed;
    out->game = fresh;
    return true;
}

bool ops_remove(OperationEngine *engine, const LexLine *line, Game *out, Error *err) {
    static const char *const allowed[] = {"id"};
    if (!lex_ensure_allowed(line, allowed, 1, err)) return false;
    if (!lex_ensure_required(line, allowed, 1, err)) return false;
    const Game *found = reg_find(&engine->registry, lex_arg(line, "id"));
    if (found == NULL) {
        err_set(err, "NOT_FOUND", lex_arg(line, "id"));
        return false;
    }
    Game old = *found;
    if (!ops_capture(engine, err)) return false;
    if (!reg_remove(&engine->registry, old.id, &old, err)) return false;
    *out = old;
    return true;
}

bool ops_set_preferences(OperationEngine *engine, const LexLine *line, Error *err) {
    Preferences fresh;
    if (!dom_build_preferences(line, &fresh, err)) return false;
    if (!ops_capture(engine, err)) return false;
    engine->pref = fresh;
    engine->has_pref = true;
    return true;
}

bool ops_recommend_top(const OperationEngine *engine, const LexLine *line, int *top, Error *err) {
    static const char *const allowed[] = {"top"};
    if (!lex_ensure_allowed(line, allowed, 1, err)) return false;
    if (!engine->has_pref) {
        err_set(err, "NO_PROFILE", "");
        return false;
    }
    int64_t value = 0;
    if (!lex_decode_int(line, "top", false, engine->pref.top, &value, err)) return false;
    if (value < 1 || value > 50) {
        err_set(err, "BAD_ARG", "top");
        return false;
    }
    *top = (int)value;
    return true;
}

bool ops_rollback(OperationEngine *engine, const LexLine *line, RollbackOutcome *out, Error *err) {
    static const char *const allowed[] = {"steps"};
    if (!lex_ensure_allowed(line, allowed, 1, err)) return false;
    if (!lex_ensure_required(line, allowed, 1, err)) return false;
    int64_t steps = 0;
    if (!lex_decode_int(line, "steps", true, 0, &steps, err)) return false;
    bool has_pref = false;
    Preferences pref;
    memset(&pref, 0, sizeof(pref));
    size_t remaining = 0;
    if (!jrn_rollback(&engine->journal, steps, &engine->registry, &has_pref, &pref, &remaining, err))
        return false;
    engine->has_pref = has_pref;
    engine->pref = pref;
    out->steps = steps;
    out->remaining = remaining;
    out->has_pref = has_pref;
    out->pref = pref;
    return true;
}

void ops_free(OperationEngine *engine) {
    jrn_free(&engine->journal);
}
