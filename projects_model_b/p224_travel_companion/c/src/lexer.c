#include "common.h"

void lex_copy(char *dst, size_t cap, const char *src) {
    size_t len;
    if (cap == 0) {
        return;
    }
    len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

bool lex_valid_word(const char *text) {
    size_t i;
    size_t len = strlen(text);
    if (len == 0) {
        return false;
    }
    for (i = 0; i < len; i++) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = (ch >= '0' && ch <= '9');
        if (!alpha && !digit && ch != '_' && ch != ':' && ch != '-') {
            return false;
        }
    }
    return true;
}

static void upper_text(char *text) {
    size_t i;
    for (i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

static const char *field_value(const Request *req, const char *key) {
    int i;
    for (i = 0; i < req->count; i++) {
        if (strcmp(req->keys[i], key) == 0) {
            return req->vals[i];
        }
    }
    return NULL;
}

bool lex_has(const Request *req, const char *key) {
    return field_value(req, key) != NULL;
}

static bool key_exists(const Request *req, const char *key) {
    int i;
    for (i = 0; i < req->count; i++) {
        if (strcmp(req->keys[i], key) == 0) {
            return true;
        }
    }
    return false;
}

static bool key_chars_ok(const char *start, const char *stop) {
    const char *scan;
    if (start == stop) {
        return false;
    }
    for (scan = start; scan < stop; scan++) {
        if (!(*scan >= 'a' && *scan <= 'z') && *scan != '_') {
            return false;
        }
    }
    return true;
}

StatusCode lex_split(const char *line, Request *req, char *err) {
    char work[LINE_CAP];
    char *token;
    memset(req, 0, sizeof(Request));
    lex_copy(work, sizeof(work), line);
    token = strtok(work, " \t\r\n\f\v");
    if (token == NULL) {
        req->blank = true;
        return ST_OK;
    }
    lex_copy(req->verb, sizeof(req->verb), token);
    upper_text(req->verb);
    while ((token = strtok(NULL, " \t\r\n\f\v")) != NULL) {
        char *eq = strchr(token, '=');
        char keybuf[LEX_KEY_CAP];
        size_t key_len;
        if (eq == NULL || eq == token) {
            lex_copy(err, ERR_CAP, "SYNTAX");
            return ST_BAD_ARG;
        }
        key_len = (size_t)(eq - token);
        if (!key_chars_ok(token, eq) || strchr(eq + 1, '=') != NULL) {
            lex_copy(err, ERR_CAP, "SYNTAX");
            return ST_BAD_ARG;
        }
        if (key_len >= LEX_KEY_CAP || req->count >= LEX_MAX_FIELDS) {
            lex_copy(err, ERR_CAP, "SYNTAX");
            return ST_BAD_ARG;
        }
        lex_copy(keybuf, sizeof(keybuf), token);
        keybuf[key_len] = '\0';
        if (key_exists(req, keybuf)) {
            lex_copy(err, ERR_CAP, "DUP_KEY");
            return ST_BAD_ARG;
        }
        lex_copy(req->keys[req->count], LEX_KEY_CAP, keybuf);
        lex_copy(req->vals[req->count], LEX_VAL_CAP, eq + 1);
        req->count += 1;
    }
    return ST_OK;
}

static StatusCode parse_i64(const char *text, int64_t *out, char *err) {
    size_t start = 0;
    size_t len = strlen(text);
    bool negative = false;
    int64_t value = 0;
    size_t i;
    if (len == 0) {
        lex_copy(err, ERR_CAP, "BAD_INT");
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (start >= len) {
        lex_copy(err, ERR_CAP, "BAD_INT");
        return ST_BAD_ARG;
    }
    for (i = start; i < len; i++) {
        int64_t digit;
        if (text[i] < '0' || text[i] > '9') {
            lex_copy(err, ERR_CAP, "BAD_INT");
            return ST_BAD_ARG;
        }
        digit = (int64_t)(text[i] - '0');
        if (value > 4000000000000000000LL) {
            continue;
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_req_int(const Request *req, const char *key, int64_t *out, char *err) {
    const char *raw = field_value(req, key);
    char label[ERR_CAP];
    if (raw == NULL) {
        lex_copy(label, sizeof(label), key);
        upper_text(label);
        snprintf(err, ERR_CAP, "MISSING_%s", label);
        return ST_BAD_ARG;
    }
    return parse_i64(raw, out, err);
}

StatusCode lex_opt_int(const Request *req, const char *key, int64_t fallback, int64_t *out,
                       char *err) {
    const char *raw = field_value(req, key);
    if (raw == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return parse_i64(raw, out, err);
}

StatusCode lex_req_word(const Request *req, const char *key, char *out, size_t cap, char *err) {
    const char *raw = field_value(req, key);
    char label[ERR_CAP];
    if (raw == NULL) {
        lex_copy(label, sizeof(label), key);
        upper_text(label);
        snprintf(err, ERR_CAP, "MISSING_%s", label);
        return ST_BAD_ARG;
    }
    if (!lex_valid_word(raw)) {
        lex_copy(err, ERR_CAP, "BAD_WORD");
        return ST_BAD_ARG;
    }
    lex_copy(out, cap, raw);
    return ST_OK;
}

StatusCode lex_opt_word(const Request *req, const char *key, char *out, size_t cap, char *err) {
    const char *raw = field_value(req, key);
    if (raw == NULL) {
        lex_copy(out, cap, "");
        return ST_OK;
    }
    return lex_req_word(req, key, out, cap, err);
}

StatusCode lex_req_enum(const Request *req, const char *key, const char *const *allowed, int count,
                        char *out, size_t cap, char *err) {
    const char *raw = field_value(req, key);
    char token[LEX_VAL_CAP];
    char label[ERR_CAP];
    int i;
    if (raw == NULL) {
        lex_copy(label, sizeof(label), key);
        upper_text(label);
        snprintf(err, ERR_CAP, "MISSING_%s", label);
        return ST_BAD_ARG;
    }
    lex_copy(token, sizeof(token), raw);
    upper_text(token);
    for (i = 0; i < count; i++) {
        if (strcmp(allowed[i], token) == 0) {
            lex_copy(out, cap, token);
            return ST_OK;
        }
    }
    lex_copy(err, ERR_CAP, "BAD_ENUM");
    return ST_BAD_ARG;
}

StatusCode lex_opt_enum(const Request *req, const char *key, const char *const *allowed, int count,
                        const char *fallback, char *out, size_t cap, char *err) {
    const char *raw = field_value(req, key);
    if (raw == NULL) {
        lex_copy(out, cap, fallback);
        return ST_OK;
    }
    return lex_req_enum(req, key, allowed, count, out, cap, err);
}
