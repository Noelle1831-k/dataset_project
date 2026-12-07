#include "common.h"

int lex_tokenize(const char *line, char *arena, size_t cap, char *tokens[], int max_tokens) {
    size_t len = strlen(line);
    int count = 0;
    char *p = arena;
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(arena, line, len);
    arena[len] = '\0';
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            *p = '\0';
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = p;
            count += 1;
        }
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
    }
    return count;
}

StatusCode lex_verb(const char *raw, char *verb, size_t cap, const char **err) {
    static const char *known[] = {"REGISTER", "UPDATE", "REMOVE", "BUDGET", "ROLLBACK",
                                  "REPORT", "LEADERBOARD", "EXIT", "QUIT"};
    size_t len = strlen(raw);
    size_t i;
    if (len == 0 || len >= cap) {
        *err = "UNKNOWN_CMD";
        return ST_BAD_ARG;
    }
    for (i = 0; i < len; i += 1) {
        verb[i] = (char)toupper((unsigned char)raw[i]);
    }
    verb[len] = '\0';
    for (i = 0; i < sizeof(known) / sizeof(known[0]); i += 1) {
        if (strcmp(verb, known[i]) == 0) {
            return ST_OK;
        }
    }
    *err = "UNKNOWN_CMD";
    return ST_BAD_ARG;
}

StatusCode lex_int(const char *text, int64_t lo, int64_t hi, const char *code,
                   int64_t *out, const char **err) {
    size_t len = strlen(text);
    size_t i = 0;
    int negative = 0;
    int64_t value = 0;
    if (len == 0 || len > 12) {
        *err = code;
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        i = 1;
    }
    if (i >= len) {
        *err = code;
        return ST_BAD_ARG;
    }
    for (; i < len; i += 1) {
        if (!isdigit((unsigned char)text[i])) {
            *err = code;
            return ST_BAD_ARG;
        }
        value = value * 10 + (int64_t)(text[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        *err = code;
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_category(const char *text, char *out, const char **err) {
    size_t len = strlen(text);
    size_t i;
    if (len == 0 || len > 16 || text[0] < 'a' || text[0] > 'z') {
        *err = "BAD_CATEGORY";
        return ST_BAD_ARG;
    }
    for (i = 1; i < len; i += 1) {
        char ch = text[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            *err = "BAD_CATEGORY";
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, len);
    out[len] = '\0';
    return ST_OK;
}

StatusCode lex_pair(const char *token, char *key, size_t kcap, char *value,
                    size_t vcap, const char **err) {
    const char *at = strchr(token, '=');
    size_t klen;
    size_t vlen;
    if (at == NULL || at == token) {
        *err = "ARG_SHAPE";
        return ST_BAD_ARG;
    }
    klen = (size_t)(at - token);
    vlen = strlen(at + 1);
    if (klen >= kcap || vlen >= vcap) {
        *err = "ARG_SHAPE";
        return ST_BAD_ARG;
    }
    memcpy(key, token, klen);
    key[klen] = '\0';
    memcpy(value, at + 1, vlen);
    value[vlen] = '\0';
    return ST_OK;
}

StatusCode lex_arity(int ntok, int want, const char **err) {
    if (ntok != want) {
        *err = "ARG_COUNT";
        return ST_BAD_ARG;
    }
    return ST_OK;
}
