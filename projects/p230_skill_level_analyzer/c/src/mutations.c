#include "app.h"

static int guard_history(const History *history) {
    if (history_full(history)) {
        return fail_with("ERR CAP");
    }
    return 1;
}

int create_skill(Store *store, History *history, char *tokens[], Skill *out) {
    int id = 0;
    int attr = 0;
    int complexity = 0;
    int progression = 0;
    if (!parse_positive(tokens[1], &id)) {
        return 0;
    }
    if (!parse_name(tokens[2], out->name, sizeof(out->name))) {
        return 0;
    }
    if (!parse_bounded(tokens[3], 1, 100, &attr)) {
        return 0;
    }
    if (!parse_bounded(tokens[4], 1, 100, &complexity)) {
        return 0;
    }
    if (!parse_bounded(tokens[5], 1, 100, &progression)) {
        return 0;
    }
    if (store_has(store, id)) {
        return fail_with("ERR DUP");
    }
    if (store_size(store) >= MAX_SKILLS) {
        return fail_with("ERR CAP");
    }
    if (!guard_history(history)) {
        return 0;
    }
    out->id = id;
    out->attr = attr;
    out->complexity = complexity;
    out->progression = progression;
    if (!store_insert(store, out)) {
        return fail_with("ERR CAP");
    }
    history_record_add(history, out);
    return 1;
}

int update_skill(Store *store, History *history, char *tokens[], Skill *old, Skill *fresh) {
    int id = 0;
    int attr = 0;
    int complexity = 0;
    int progression = 0;
    if (!parse_positive(tokens[1], &id)) {
        return 0;
    }
    if (!parse_bounded(tokens[2], 1, 100, &attr)) {
        return 0;
    }
    if (!parse_bounded(tokens[3], 1, 100, &complexity)) {
        return 0;
    }
    if (!parse_bounded(tokens[4], 1, 100, &progression)) {
        return 0;
    }
    if (!store_get(store, id, old)) {
        return fail_with("ERR NOT_FOUND");
    }
    if (!guard_history(history)) {
        return 0;
    }
    *fresh = *old;
    fresh->attr = attr;
    fresh->complexity = complexity;
    fresh->progression = progression;
    store_replace(store, fresh);
    history_record_update(history, old);
    return 1;
}

int delete_skill(Store *store, History *history, char *tokens[], Skill *out) {
    int id = 0;
    if (!parse_positive(tokens[1], &id)) {
        return 0;
    }
    if (!store_get(store, id, out)) {
        return fail_with("ERR NOT_FOUND");
    }
    if (!guard_history(history)) {
        return 0;
    }
    Skill removed;
    store_remove(store, id, &removed);
    *out = removed;
    history_record_delete(history, out);
    return 1;
}
