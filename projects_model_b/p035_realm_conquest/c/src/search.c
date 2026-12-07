#include "common.h"

static bool option_int(const Pair *args, int nargs, const char *key, int64_t *value) {
    int at = lex_find(args, nargs, key);
    return at >= 0 && lex_parse_int(args[at].value, value);
}

static const char *option_text(const Pair *args, int nargs, const char *key) {
    int at = lex_find(args, nargs, key);
    return at < 0 ? NULL : args[at].value;
}

static bool army_before(const Army *left, const Army *right, const char *sort_key) {
    if (strcmp(sort_key, "troops") == 0 && left->troops != right->troops) {
        return left->troops > right->troops;
    }
    if (strcmp(sort_key, "terrain") == 0 && strcmp(left->terrain, right->terrain) != 0) {
        return strcmp(left->terrain, right->terrain) < 0;
    }
    if (strcmp(sort_key, "realm") == 0 && strcmp(left->realm, right->realm) != 0) {
        return strcmp(left->realm, right->realm) < 0;
    }
    return strcmp(left->ident, right->ident) < 0;
}

void srch_select(const Registry *reg, const Pair *args, int nargs,
                 char *out, size_t cap) {
    static const char *const fields[] = {"army", "realm", "terrain", "status",
                                         "min_troops", "sort", "limit"};
    if (!lex_accept(args, nargs, fields, 7, NULL, 0)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    const char *ident = option_text(args, nargs, "army");
    const char *realm = option_text(args, nargs, "realm");
    const char *terrain = option_text(args, nargs, "terrain");
    const char *status = option_text(args, nargs, "status");
    const char *sort_key = option_text(args, nargs, "sort");
    int64_t minimum = 0;
    int64_t limit = 10;
    if (ident != NULL && !lex_name(ident)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (realm != NULL && !lex_name(realm)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (terrain != NULL && !lex_terrain(terrain)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (status != NULL && !lex_status(status)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (lex_find(args, nargs, "min_troops") >= 0 &&
        !option_int(args, nargs, "min_troops", &minimum)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (lex_find(args, nargs, "limit") >= 0 &&
        !option_int(args, nargs, "limit", &limit)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (sort_key != NULL && !lex_sort(sort_key)) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (limit < 1 || limit > 100) {
        snprintf(out, cap, "ERR BAD_ARGS");
        return;
    }
    if (sort_key == NULL) {
        sort_key = "id";
    }
    const Army *matches[MAX_ARMIES];
    int count = 0;
    int index = 0;
    while (index < reg->army_count) {
        const Army *army = &reg->armies[index];
        bool keep = true;
        if (ident != NULL && strcmp(army->ident, ident) != 0) keep = false;
        if (realm != NULL && strcmp(army->realm, realm) != 0) keep = false;
        if (terrain != NULL && strcmp(army->terrain, terrain) != 0) keep = false;
        if (status != NULL && strcmp(army->status, status) != 0) keep = false;
        if (army->troops < minimum) keep = false;
        if (keep) {
            matches[count] = army;
            ++count;
        }
        ++index;
    }
    int outer = 1;
    while (outer < count) {
        const Army *value = matches[outer];
        int inner = outer;
        while (inner > 0 && army_before(value, matches[inner - 1], sort_key)) {
            matches[inner] = matches[inner - 1];
            --inner;
        }
        matches[inner] = value;
        ++outer;
    }
    char rows[8192];
    size_t used = 0;
    int shown = count < (int)limit ? count : (int)limit;
    rows[0] = '\0';
    index = 0;
    while (index < shown) {
        const Army *army = matches[index];
        if (used > 0 && used < sizeof(rows)) {
            rows[used++] = ';';
            rows[used] = '\0';
        }
        snprintf(rows + used, sizeof(rows) - used, "%s:%s:%lld:%s:%s",
                 army->ident, army->realm, (long long)army->troops,
                 army->terrain, army->status);
        used = strlen(rows);
        ++index;
    }
    if (used == 0) {
        snprintf(rows, sizeof(rows), "-");
    }
    snprintf(out, cap, "OK FILTER count=%d rows=%s", count, rows);
}
