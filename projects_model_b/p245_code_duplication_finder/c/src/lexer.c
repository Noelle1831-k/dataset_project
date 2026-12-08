#include "common.h"

static bool key_allowed(const char *key, const char *const *allowed,
                        int nallowed) {
    for (int index = 0; index < nallowed; ++index) {
        if (strcmp(key, allowed[index]) == 0) return true;
    }
    return false;
}

bool lex_tokenize(char *line, WordList *out) {
    out->count = 0;
    out->overflow = false;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            ++cursor;
        }
        if (*cursor == '\0') break;
        if (out->count >= MAX_ARGS) {
            out->overflow = true;
            break;
        }
        out->items[out->count] = cursor;
        out->count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) ++cursor;
    }
    return !out->overflow;
}

StatusCode lex_read_pairs(char **args, int nargs,
                          const char *const *allowed, int nallowed,
                          const char *const *required, int nrequired,
                          PairList *out) {
    out->count = 0;
    for (int index = 0; index < nargs; ++index) {
        char *eq = strchr(args[index], '=');
        if (eq == NULL) return ST_SYNTAX;
        *eq = '\0';
        const char *key = args[index];
        if (!key_allowed(key, allowed, nallowed)) return ST_SYNTAX;
        for (int seen = 0; seen < out->count; ++seen) {
            if (strcmp(out->keys[seen], key) == 0) return ST_SYNTAX;
        }
        if (out->count >= MAX_ARGS) return ST_SYNTAX;
        out->keys[out->count] = args[index];
        out->values[out->count] = eq + 1;
        out->count += 1;
    }
    for (int need = 0; need < nrequired; ++need) {
        if (lex_field(out, required[need]) == NULL) return ST_SYNTAX;
    }
    return ST_OK;
}

const char *lex_field(const PairList *pairs, const char *key) {
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->keys[index], key) == 0) return pairs->values[index];
    }
    return NULL;
}

StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high,
                         int64_t *out) {
    if (raw == NULL || *raw == '\0') return ST_BAD_ARG;
    const size_t len = strlen(raw);
    if (len > 12) return ST_BAD_ARG;
    const size_t start = raw[0] == '-' ? 1 : 0;
    if (start == len) return ST_BAD_ARG;
    for (size_t index = start; index < len; ++index) {
        if (!isdigit((unsigned char)raw[index])) return ST_BAD_ARG;
    }
    const int64_t value = (int64_t)strtoll(raw, NULL, 10);
    if (value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}

static bool name_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
           ch == '_' || ch == '.' || ch == '-';
}

StatusCode lex_parse_name(const char *raw, char *out) {
    if (raw == NULL) return ST_BAD_ARG;
    const size_t len = strlen(raw);
    if (len < 1 || len > NAME_WIDTH) return ST_BAD_ARG;
    const char head = raw[0];
    const bool head_ok = (head >= 'a' && head <= 'z') ||
                         (head >= '0' && head <= '9');
    if (!head_ok) return ST_BAD_ARG;
    for (size_t index = 1; index < len; ++index) {
        if (!name_char(raw[index])) return ST_BAD_ARG;
    }
    memcpy(out, raw, len + 1);
    return ST_OK;
}

StatusCode lex_parse_tokens(const char *raw, int max_count, TokBuf *out) {
    out->count = 0;
    if (raw == NULL || *raw == '\0') return ST_RANGE;
    int parts = 1;
    for (const char *scan = raw; *scan != '\0'; ++scan) {
        if (*scan == ',') parts += 1;
    }
    if (parts > max_count) return ST_RANGE;
    const char *start = raw;
    for (;;) {
        const char *comma = strchr(start, ',');
        const size_t len = comma != NULL ? (size_t)(comma - start) : strlen(start);
        if (len < 1 || len > MAX_WORD) return ST_BAD_ARG;
        for (size_t index = 0; index < len; ++index) {
            const char ch = start[index];
            const bool ok = (ch >= 'a' && ch <= 'z') ||
                            (ch >= '0' && ch <= '9') || ch == '_';
            if (!ok) return ST_BAD_ARG;
        }
        memcpy(out->items[out->count], start, len);
        out->items[out->count][len] = '\0';
        out->count += 1;
        if (comma == NULL) break;
        start = comma + 1;
    }
    return ST_OK;
}

StatusCode lex_parse_optional(const PairList *pairs, const char *key,
                              int64_t fallback, int64_t low, int64_t high,
                              int64_t *out) {
    const char *raw = lex_field(pairs, key);
    if (raw == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_parse_int(raw, low, high, out);
}
