#include "common.h"

const char *st_code(StatusCode st) {
    switch (st) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_DUPLICATE:
        return "DUPLICATE";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_RANGE:
        return "RANGE";
    default:
        return "ARG";
    }
}

static bool key_is_valid(const char *key) {
    size_t len = strlen(key);
    size_t i;
    if (len == 0 || len > KEY_LEN) {
        return false;
    }
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (i = 1; i < len; i++) {
        char c = key[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_')) {
            return false;
        }
    }
    return true;
}

static bool digits_valid(const char *raw) {
    size_t len = strlen(raw);
    size_t pos = 0;
    size_t digits;
    if (len == 0) {
        return false;
    }
    if (raw[0] == '-') {
        pos = 1;
    }
    if (pos >= len) {
        return false;
    }
    digits = len - pos;
    if (digits > 9) {
        return false;
    }
    while (pos < len) {
        if (raw[pos] < '0' || raw[pos] > '9') {
            return false;
        }
        pos++;
    }
    return true;
}

StatusCode lex_tokenize(const char *line, Tokens *out) {
    size_t pos = 0;
    size_t len = strlen(line);
    out->count = 0;
    while (pos < len) {
        size_t start;
        while (pos < len && isspace((unsigned char)line[pos])) {
            pos++;
        }
        if (pos >= len) {
            break;
        }
        start = pos;
        while (pos < len && !isspace((unsigned char)line[pos])) {
            pos++;
        }
        if (out->count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        if (pos - start > TOKEN_LEN) {
            return ST_SYNTAX;
        }
        memcpy(out->text[out->count], line + start, pos - start);
        out->text[out->count][pos - start] = '\0';
        out->count++;
    }
    if (out->count == 0) {
        return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_decode_kv(const Tokens *tokens, Fields *out) {
    int index;
    out->count = 0;
    for (index = 1; index < tokens->count; index++) {
        const char *token = tokens->text[index];
        const char *eq = strchr(token, '=');
        char key[KEY_LEN + 1];
        size_t key_len;
        const char *raw;
        int prior;
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        key_len = (size_t)(eq - token);
        if (key_len > KEY_LEN) {
            return ST_SYNTAX;
        }
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        raw = eq + 1;
        if (!key_is_valid(key) || raw[0] == '\0') {
            return ST_SYNTAX;
        }
        for (prior = 0; prior < out->count; prior++) {
            if (strcmp(out->keys[prior], key) == 0) {
                return ST_SYNTAX;
            }
        }
        strcpy(out->keys[out->count], key);
        if (strlen(raw) > TOKEN_LEN) {
            return ST_SYNTAX;
        }
        strcpy(out->values[out->count], raw);
        out->count++;
    }
    return ST_OK;
}

const char *fields_get(const Fields *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return fields->values[index];
        }
    }
    return NULL;
}

bool fields_has(const Fields *fields, const char *key) {
    return fields_get(fields, key) != NULL;
}

StatusCode lex_allow_only(const Fields *fields, const char *const *allowed, int n) {
    int index;
    int slot;
    for (index = 0; index < fields->count; index++) {
        bool known = false;
        for (slot = 0; slot < n; slot++) {
            if (strcmp(fields->keys[index], allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_require(const Fields *fields, const char *const *keys, int n) {
    int slot;
    for (slot = 0; slot < n; slot++) {
        if (!fields_has(fields, keys[slot])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const Fields *fields, const char *key, int64_t low, int64_t high,
                   bool required, int64_t fallback, int64_t *out) {
    const char *raw = fields_get(fields, key);
    long long value;
    if (raw == NULL) {
        if (!required) {
            *out = fallback;
            return ST_OK;
        }
        return ST_BAD_ARG;
    }
    if (!digits_valid(raw)) {
        return ST_BAD_ARG;
    }
    value = strtoll(raw, NULL, 10);
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = (int64_t)value;
    return ST_OK;
}

StatusCode lex_id(const Fields *fields, const char *key, char *out, size_t cap) {
    const char *raw = fields_get(fields, key);
    size_t len;
    size_t index;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    len = strlen(raw);
    if (len == 0 || len > MAX_ID || cap < len + 1) {
        return ST_RANGE;
    }
    for (index = 0; index < len; index++) {
        char c = raw[index];
        bool ok = (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') ||
                  (c >= '0' && c <= '9') || c == '_' || c == '-';
        if (!ok) {
            return ST_RANGE;
        }
    }
    memcpy(out, raw, len + 1);
    return ST_OK;
}

StatusCode lex_code(const Fields *fields, const char *key, char *out, size_t cap) {
    const char *raw = fields_get(fields, key);
    size_t len;
    size_t index;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    len = strlen(raw);
    if (len == 0 || len > MAX_CODE || cap < len + 1) {
        return ST_RANGE;
    }
    if (!((raw[0] >= 'A' && raw[0] <= 'Z') || (raw[0] >= 'a' && raw[0] <= 'z'))) {
        return ST_RANGE;
    }
    for (index = 1; index < len; index++) {
        char c = raw[index];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
            return ST_RANGE;
        }
    }
    memcpy(out, raw, len + 1);
    return ST_OK;
}

StatusCode lex_mode(const Fields *fields, const char *key, Mode *out) {
    const char *raw = fields_get(fields, key);
    int index;
    if (raw == NULL) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < MODE_COUNT; index++) {
        if (strcmp(raw, dom_mode_name((Mode)index)) == 0) {
            *out = (Mode)index;
            return ST_OK;
        }
    }
    return ST_RANGE;
}

StatusCode lex_optional_mode(const Fields *fields, const char *key, Mode *out, bool *present) {
    if (!fields_has(fields, key)) {
        if (present != NULL) {
            *present = false;
        }
        return ST_OK;
    }
    if (present != NULL) {
        *present = true;
    }
    return lex_mode(fields, key, out);
}

StatusCode lex_optional_code(const Fields *fields, const char *key, char *out,
                             bool *present) {
    if (!fields_has(fields, key)) {
        if (present != NULL) {
            *present = false;
        }
        return ST_OK;
    }
    if (present != NULL) {
        *present = true;
    }
    return lex_code(fields, key, out, MAX_CODE + 1);
}
