#include "common.h"

static int structure_compare(const Structure *left, const Structure *right,
                             const char *sort_name) {
    int compared = 0;
    if (strcmp(sort_name, "level") == 0) {
        compared = left->level < right->level ? -1 : left->level > right->level ? 1 : 0;
    } else if (strcmp(sort_name, "kind") == 0) {
        compared = strcmp(left->kind, right->kind);
    }
    if (compared == 0) {
        compared = left->id < right->id ? -1 : left->id > right->id ? 1 : 0;
    }
    return compared;
}

static bool selected_less(const Structure *left, const Structure *right,
                          const char *sort_name, int desc) {
    const int compared = structure_compare(left, right, sort_name);
    return desc == 0 ? compared < 0 : compared > 0;
}

static bool search_keys_ok(const LexResult *args, Error *err) {
    static const char *allowed[] = {"kind", "min_level", "max_level", "sort", "desc", "top"};
    for (int index = 0; index < args->argc; index++) {
        bool found = false;
        for (size_t check = 0; check < sizeof(allowed) / sizeof(allowed[0]); check++) {
            if (strcmp(args->keys[index], allowed[check]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            char detail[32];
            snprintf(detail, sizeof(detail), "key=%s", args->keys[index]);
            err_set(err, "ARG", detail);
            return false;
        }
    }
    return true;
}

bool srch_filter(const Registry *reg, const char *planet,
                 const LexResult *args, LineBuffer *out, Error *err) {
    if (!search_keys_ok(args, err)) {
        return false;
    }
    char kind[KIND_TEXT] = "";
    if (lex_has(args, "kind")) {
        snprintf(kind, sizeof(kind), "%s", lex_value(args, "kind"));
        lex_lower(kind);
    }
    if (kind[0] != '\0' && dom_build(kind) == NULL) {
        err_set(err, "ARG", "key=kind");
        return false;
    }
    i64 min_level = 1;
    i64 max_level = 5;
    if (lex_has(args, "min_level") &&
        !lex_parse_int(lex_value(args, "min_level"), 1, 5, &min_level)) {
        err_set(err, "BOUNDS", "key=min_level");
        return false;
    }
    if (lex_has(args, "max_level") &&
        !lex_parse_int(lex_value(args, "max_level"), 1, 5, &max_level)) {
        err_set(err, "BOUNDS", "key=max_level");
        return false;
    }
    if (min_level > max_level) {
        err_set(err, "BOUNDS", "key=level_range");
        return false;
    }
    char sort_name[KIND_TEXT] = "id";
    if (lex_has(args, "sort")) {
        snprintf(sort_name, sizeof(sort_name), "%s", lex_value(args, "sort"));
        lex_lower(sort_name);
    }
    if (strcmp(sort_name, "id") != 0 && strcmp(sort_name, "level") != 0 &&
        strcmp(sort_name, "kind") != 0) {
        err_set(err, "ARG", "key=sort");
        return false;
    }
    i64 desc = 0;
    if (lex_has(args, "desc") &&
        !lex_parse_int(lex_value(args, "desc"), 0, 1, &desc)) {
        err_set(err, "BOUNDS", "key=desc");
        return false;
    }
    i64 top = 0;
    const bool has_top = lex_has(args, "top");
    if (has_top && !lex_parse_int(lex_value(args, "top"), 0, 100, &top)) {
        err_set(err, "BOUNDS", "key=top");
        return false;
    }

    Structure chosen[MAX_STRUCTURES];
    int chosen_count = 0;
    for (int index = 0; index < reg->count; index++) {
        const Structure *item = &reg->items[index];
        if (kind[0] != '\0' && strcmp(item->kind, kind) != 0) {
            continue;
        }
        if (item->level < (int)min_level || item->level > (int)max_level) {
            continue;
        }
        chosen[chosen_count++] = *item;
    }
    for (int index = 1; index < chosen_count; index++) {
        Structure key = chosen[index];
        int position = index - 1;
        while (position >= 0 &&
               selected_less(&key, &chosen[position], sort_name, (int)desc)) {
            chosen[position + 1] = chosen[position];
            position--;
        }
        chosen[position + 1] = key;
    }
    int visible = chosen_count;
    if (has_top && top < (i64)visible) {
        visible = (int)top;
    }
    lines_add(out, "OK FILTER count=%d", visible);
    for (int index = 0; index < visible; index++) {
        char label[16];
        dom_label(&chosen[index], label, sizeof(label));
        lines_add(out, "STRUCT id=%s kind=%s level=%d output=%lld",
                  label, chosen[index].kind, chosen[index].level,
                  (long long)dom_structure_output(chosen[index].kind,
                                                  chosen[index].level, planet));
    }
    return true;
}
