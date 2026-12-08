#include "common.h"

bool dom_parse_schema(const char *text, Column *cols, int *count) {
    Parts parts;
    if (!lex_parts(text, ',', &parts) || parts.count > MAX_COLS) return false;
    int used = 0;
    for (int i = 0; i < parts.count; ++i) {
        const char *colon = strchr(parts.items[i], ':');
        if (colon == NULL || strchr(colon + 1, ':') != NULL) return false;
        const size_t name_len = (size_t)(colon - parts.items[i]);
        if (name_len >= MAX_NAME) return false;
        char name[MAX_NAME];
        memcpy(name, parts.items[i], name_len);
        name[name_len] = '\0';
        if (!lex_name(name, 12, cols[used].name)) return false;
        char kind_text[MAX_TOKEN];
        lex_lower(colon + 1, kind_text);
        const int kind = lex_type(kind_text);
        if (kind < 0) return false;
        for (int j = 0; j < used; ++j) {
            if (strcmp(cols[j].name, cols[used].name) == 0) return false;
        }
        cols[used].kind = kind;
        ++used;
    }
    if (used == 0) return false;
    *count = used;
    return true;
}

bool dom_canonical_cell(const char *token, int kind, char *out) {
    if (kind == KIND_INT) {
        int64_t value = 0;
        if (!lex_int(token, &value, INT64_C(-1000000000), INT64_C(1000000000))) return false;
        snprintf(out, MAX_CELL, "%" PRId64, value);
        return true;
    }
    if (kind == KIND_BOOL) return lex_bool(token, out);
    if (kind == KIND_STR) {
        if (!lex_valid_str(token)) return false;
        strcpy(out, token);
        return true;
    }
    return false;
}

bool dom_convert_cell(const char *cell, int source_kind, int target_kind, char *out) {
    if (source_kind == target_kind) {
        strcpy(out, cell);
        return true;
    }
    if (target_kind == KIND_INT) {
        if (source_kind == KIND_BOOL) {
            strcpy(out, strcmp(cell, "true") == 0 ? "1" : "0");
            return true;
        }
        int64_t value = 0;
        if (!lex_int(cell, &value, INT64_C(-1000000000), INT64_C(1000000000))) return false;
        snprintf(out, MAX_CELL, "%" PRId64, value);
        return true;
    }
    if (target_kind == KIND_BOOL) return lex_bool(cell, out);
    if (target_kind == KIND_STR) {
        if (source_kind == KIND_BOOL) {
            strcpy(out, cell);
            return true;
        }
        if (!lex_valid_str(cell)) return false;
        strcpy(out, cell);
        return true;
    }
    return false;
}
