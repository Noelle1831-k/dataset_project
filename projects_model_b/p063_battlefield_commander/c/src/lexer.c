#include "common.h"

const char *status_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_RANGE: return "RANGE";
        case ST_SUPPLIES: return "SUPPLIES";
        case ST_STATE: return "STATE";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_SYNTAX: return "SYNTAX";
        default: return "ARG";
    }
}

bool lex_parse_i64(const char *text, int64_t *value) {
    size_t pos = 0;
    bool negative = false;
    int64_t magnitude = 0;
    if (text == NULL || text[0] == '\0') return false;
    if (text[0] == '-') {
        negative = true;
        pos = 1;
    } else if (text[0] == '+') {
        return false;
    }
    if (text[pos] == '\0') return false;
    for (; text[pos] != '\0'; pos++) {
        char ch = text[pos];
        int digit;
        if (ch < '0' || ch > '9') return false;
        digit = ch - '0';
        if (magnitude > (INT64_MAX - digit) / 10) return false;
        magnitude = magnitude * 10 + digit;
    }
    *value = negative ? -magnitude : magnitude;
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

bool lex_valid_id(const char *text) {
    size_t idx;
    size_t len = strlen(text);
    if (len < 1 || len > 8) return false;
    for (idx = 0; idx < len; idx++) {
        char ch = text[idx];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') return false;
    }
    return true;
}

const char *lex_find(const Lexed *lexed, const char *key) {
    int idx;
    for (idx = 0; idx < lexed->nargs; idx++) {
        if (strcmp(lexed->args[idx].key, key) == 0) return lexed->args[idx].value;
    }
    return NULL;
}

bool lex_exact(const Lexed *lexed, const char *const *required, int nrequired,
               const char *const *optional, int noptional) {
    int idx;
    int req;
    for (req = 0; req < nrequired; req++) {
        if (lex_find(lexed, required[req]) == NULL) return false;
    }
    for (idx = 0; idx < lexed->nargs; idx++) {
        bool allowed = false;
        for (req = 0; req < nrequired; req++) {
            if (strcmp(lexed->args[idx].key, required[req]) == 0) allowed = true;
        }
        for (req = 0; req < noptional; req++) {
            if (strcmp(lexed->args[idx].key, optional[req]) == 0) allowed = true;
        }
        if (!allowed) return false;
    }
    return true;
}

bool lex_optional_int(const Lexed *lexed, const char *key, int64_t low, int64_t high,
                      int64_t *value, bool *present) {
    const char *text = lex_find(lexed, key);
    *present = text != NULL;
    if (!*present) return true;
    if (!lex_parse_i64(text, value)) return false;
    return lex_in_range(*value, low, high);
}

bool lex_line(const char *line, Lexed *out) {
    char work[1024];
    char *token;
    int idx = 0;
    size_t len;
    memset(out, 0, sizeof(*out));
    out->status = ST_SYNTAX;
    if (strlen(line) >= sizeof(work)) return false;
    strcpy(work, line);
    token = strtok(work, " \t\r\n");
    if (token == NULL) return false;
    len = strlen(token);
    if (len < 1 || len > 12) return false;
    for (idx = 0; token[idx] != '\0'; idx++) {
        token[idx] = (char)toupper((unsigned char)token[idx]);
        if (token[idx] < 'A' || token[idx] > 'Z') return false;
    }
    strncpy(out->cmd, token, CMD_MAX - 1);
    out->cmd[CMD_MAX - 1] = '\0';
    out->nargs = 0;
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *eq = strchr(token, '=');
        size_t key_len;
        size_t value_len;
        if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) return false;
        key_len = (size_t)(eq - token);
        value_len = strlen(eq + 1);
        if (key_len >= KEY_MAX || value_len >= VALUE_MAX) return false;
        if (out->nargs >= BF_ARG_MAX) {
            out->status = ST_BAD_ARG;
            return false;
        }
        for (idx = 0; idx < out->nargs; idx++) {
            if (strncmp(out->args[idx].key, token, key_len) == 0 &&
                out->args[idx].key[key_len] == '\0') {
                out->status = ST_BAD_ARG;
                return false;
            }
        }
        memcpy(out->args[out->nargs].key, token, key_len);
        out->args[out->nargs].key[key_len] = '\0';
        memcpy(out->args[out->nargs].value, eq + 1, value_len + 1);
        out->nargs++;
    }
    out->ok = true;
    out->status = ST_OK;
    return true;
}
