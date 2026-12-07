#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "SYNTAX";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_STATE: return "STATE";
        case ST_FULL: return "FULL";
        default: return "STATE";
    }
}

StatusCode lex_split(const char *line, char tokens[][TOKEN_MAX],
                     int max_tokens, int *count) {
    int used = 0;
    size_t pos = 0;
    *count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos++;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (used >= max_tokens) {
            return ST_BAD_ARG;
        }
        size_t len = 0;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            if (len + 1 >= TOKEN_MAX) {
                return ST_BAD_ARG;
            }
            tokens[used][len++] = line[pos++];
        }
        tokens[used][len] = '\0';
        used++;
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_parse_i64(const char *text, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    size_t pos = text[0] == '-' ? 1U : 0U;
    if (text[pos] == '\0') {
        return ST_BAD_ARG;
    }
    for (size_t i = pos; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return ST_BAD_ARG;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return ST_RANGE;
    }
    *out = (int64_t)value;
    return ST_OK;
}

bool lex_has(char tokens[][TOKEN_MAX], int ntok, const char *key) {
    for (int i = 0; i < ntok; i++) {
        const char *equals = strchr(tokens[i], '=');
        if (equals != NULL && strlen(key) == (size_t)(equals - tokens[i]) &&
            strncmp(tokens[i], key, (size_t)(equals - tokens[i])) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_get_text(char tokens[][TOKEN_MAX], int ntok, const char *key,
                        char *out, size_t cap) {
    for (int i = 0; i < ntok; i++) {
        const char *equals = strchr(tokens[i], '=');
        if (equals == NULL) {
            continue;
        }
        size_t klen = (size_t)(equals - tokens[i]);
        if (strlen(key) == klen && strncmp(tokens[i], key, klen) == 0) {
            const char *value = equals + 1;
            if (strlen(value) + 1 > cap) {
                return ST_RANGE;
            }
            strcpy(out, value);
            return ST_OK;
        }
    }
    return ST_NOT_FOUND;
}

StatusCode lex_int_key(char tokens[][TOKEN_MAX], int ntok, const char *key,
                       bool required, int64_t fallback, int64_t low,
                       int64_t high, int64_t *out) {
    char text[TOKEN_MAX];
    if (!lex_has(tokens, ntok, key)) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    StatusCode status = lex_get_text(tokens, ntok, key, text, sizeof(text));
    if (status != ST_OK) {
        return status;
    }
    int64_t value = 0;
    status = lex_parse_i64(text, &value);
    if (status != ST_OK) {
        return status;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_validate_kv(char tokens[][TOKEN_MAX], int ntok,
                           const char *allowed[], int nallowed,
                           const char *required[], int nrequired) {
    char keys[MAX_TOKENS][TOKEN_MAX];
    int key_count = 0;
    for (int i = 0; i < ntok; i++) {
        const char *equals = strchr(tokens[i], '=');
        if (equals == NULL || equals == tokens[i] || equals[1] == '\0') {
            return ST_BAD_ARG;
        }
        size_t klen = (size_t)(equals - tokens[i]);
        bool known = false;
        for (int a = 0; a < nallowed; a++) {
            if (strlen(allowed[a]) == klen &&
                strncmp(tokens[i], allowed[a], klen) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
        for (int k = 0; k < key_count; k++) {
            if (strlen(keys[k]) == klen && strncmp(tokens[i], keys[k], klen) == 0) {
                return ST_BAD_ARG;
            }
        }
        if (key_count >= MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        memcpy(keys[key_count], tokens[i], klen);
        keys[key_count][klen] = '\0';
        key_count++;
    }
    for (int r = 0; r < nrequired; r++) {
        if (!lex_has(tokens, ntok, required[r])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_require_id(const char *text, char *out, size_t cap) {
    if (text == NULL || text[0] == '\0' || strlen(text) > 20 || strlen(text) + 1 > cap) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return ST_BAD_ARG;
        }
    }
    strcpy(out, text);
    return ST_OK;
}
