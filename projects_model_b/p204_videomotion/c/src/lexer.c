#include "common.h"

void lex_set_error(Error *err, const char *code, const char *detail) {
    memset(err, 0, sizeof(*err));
    lex_copy(err->code, sizeof(err->code), code);
    lex_copy(err->detail, sizeof(err->detail), detail);
}

void lex_copy(char *dst, size_t cap, const char *src) {
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

static bool lex_is_blank(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

bool lex_parse_line(const char *line, Command *out, Error *err) {
    const char *walk = line;
    memset(out, 0, sizeof(*out));
    while (*walk != '\0' && lex_is_blank(*walk)) {
        walk += 1;
    }
    if (*walk == '\0') {
        return true;
    }
    out->present = true;
    size_t vlen = 0;
    while (*walk != '\0' && !lex_is_blank(*walk)) {
        if (vlen >= sizeof(out->verb) - 1) {
            lex_set_error(err, "SYNTAX", "");
            return false;
        }
        out->verb[vlen] = (char)toupper((unsigned char)*walk);
        vlen += 1;
        walk += 1;
    }
    out->verb[vlen] = '\0';
    if (vlen > LEX_MAX_TOKEN_LEN) {
        lex_set_error(err, "SYNTAX", "");
        return false;
    }
    while (*walk != '\0') {
        while (*walk != '\0' && lex_is_blank(*walk)) {
            walk += 1;
        }
        if (*walk == '\0') {
            break;
        }
        char token[200];
        size_t tlen = 0;
        while (*walk != '\0' && !lex_is_blank(*walk)) {
            if (tlen >= sizeof(token) - 1) {
                lex_set_error(err, "SYNTAX", "");
                return false;
            }
            token[tlen] = *walk;
            tlen += 1;
            walk += 1;
        }
        token[tlen] = '\0';
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            lex_set_error(err, "SYNTAX", "");
            return false;
        }
        *eq = '\0';
        const char *key = token;
        const char *value = eq + 1;
        if (*key == '\0' || *value == '\0' || strlen(key) > LEX_MAX_TOKEN_LEN) {
            lex_set_error(err, "SYNTAX", "");
            return false;
        }
        if (out->count >= OPS_MAX_TOKENS) {
            lex_set_error(err, "SYNTAX", "");
            return false;
        }
        size_t klen = strlen(key);
        for (size_t i = 0; i < klen; ++i) {
            out->keys[out->count][i] = (char)tolower((unsigned char)key[i]);
        }
        out->keys[out->count][klen] = '\0';
        lex_copy(out->vals[out->count], sizeof(out->vals[0]), value);
        out->count += 1;
    }
    return true;
}

bool lex_arg_get(const Args *args, const char *key, const char **out) {
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], key) == 0) {
            *out = args->vals[i];
            return true;
        }
    }
    return false;
}

bool lex_decode_args(const Command *cmd, const char *const *required, int nreq,
                     const char *const *optional, int nopt, Args *out, Error *err) {
    memset(out, 0, sizeof(*out));
    for (int i = 0; i < cmd->count; ++i) {
        const char *key = cmd->keys[i];
        bool allowed = false;
        for (int r = 0; r < nreq; ++r) {
            if (strcmp(key, required[r]) == 0) {
                allowed = true;
            }
        }
        for (int o = 0; o < nopt; ++o) {
            if (strcmp(key, optional[o]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            lex_set_error(err, "ARG", key);
            return false;
        }
        const char *existing = NULL;
        if (lex_arg_get(out, key, &existing)) {
            lex_set_error(err, "SYNTAX", "");
            return false;
        }
        if (out->count >= OPS_MAX_TOKENS) {
            lex_set_error(err, "SYNTAX", "");
            return false;
        }
        lex_copy(out->keys[out->count], sizeof(out->keys[0]), key);
        lex_copy(out->vals[out->count], sizeof(out->vals[0]), cmd->vals[i]);
        out->count += 1;
    }
    for (int r = 0; r < nreq; ++r) {
        const char *found = NULL;
        if (!lex_arg_get(out, required[r], &found)) {
            lex_set_error(err, "ARG", required[r]);
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t lo, int64_t hi, int64_t *out, Error *err) {
    const char *body = text;
    if (*body == '+' || *body == '-') {
        body += 1;
    }
    size_t blen = strlen(body);
    if (blen == 0 || blen > LEX_MAX_INT_DIGITS) {
        lex_set_error(err, "ARG", text);
        return false;
    }
    for (size_t i = 0; i < blen; ++i) {
        if (!isdigit((unsigned char)body[i])) {
            lex_set_error(err, "ARG", text);
            return false;
        }
    }
    int64_t value = (int64_t)strtoll(text, NULL, 10);
    if (value < lo || value > hi) {
        lex_set_error(err, "RANGE", text);
        return false;
    }
    *out = value;
    return true;
}

bool lex_parse_id(const char *text, char *out, size_t cap, Error *err) {
    size_t len = strlen(text);
    if (len < 1 || len > DOM_MAX_ID_LEN) {
        lex_set_error(err, "ARG", text);
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            lex_set_error(err, "ARG", text);
            return false;
        }
    }
    lex_copy(out, cap, text);
    return true;
}
