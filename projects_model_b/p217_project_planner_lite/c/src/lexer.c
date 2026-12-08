#include "common.h"

static const char *const STATUS_NAMES[] = {
    "OK", "EMPTY", "BAD_ARG", "SYNTAX", "BAD_TOKEN", "BAD_INT", "RANGE",
    "BAD_STATUS", "DUP_ID", "CAPACITY", "NOT_FOUND", "SAME_STATUS",
    "BAD_TRANSITION", "EMPTY_JOURNAL", "UNKNOWN_CMD", "MISSING_ARG"
};

static bool charset_ok(const char *raw, size_t max_len, const char *extra) {
    size_t len = strlen(raw);
    if (len == 0 || len > max_len) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)raw[i];
        if (isalnum(ch)) {
            continue;
        }
        if (strchr(extra, (int)ch) != NULL) {
            continue;
        }
        return false;
    }
    return true;
}

StatusCode lex_parse(char *line, LexLine *out) {
    char *tokens[LEX_ARG_MAX + 2];
    int ntok = 0;
    char *p = line;
    out->nargs = 0;
    out->cmd[0] = '\0';
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        char *tok = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
        if (ntok < LEX_ARG_MAX + 2) {
            tokens[ntok] = tok;
        }
        ntok++;
    }
    if (ntok == 0) {
        return ST_EMPTY;
    }
    if (ntok > LEX_ARG_MAX + 1) {
        return ST_BAD_ARG;
    }
    size_t cmd_len = strlen(tokens[0]);
    if (cmd_len > LEX_CMD_MAX) {
        return ST_BAD_TOKEN;
    }
    for (size_t i = 0; i < cmd_len; i++) {
        out->cmd[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    out->cmd[cmd_len] = '\0';
    for (int i = 1; i < ntok; i++) {
        char *part = tokens[i];
        if (strlen(part) > LEX_VALUE_MAX + 17) {
            return ST_BAD_ARG;
        }
        char *eq = strchr(part, '=');
        if (eq == NULL) {
            return ST_SYNTAX;
        }
        if (eq == part || eq[1] == '\0') {
            return ST_SYNTAX;
        }
        if ((size_t)(eq - part) > 16) {
            return ST_SYNTAX;
        }
        for (char *k = part; k < eq; k++) {
            *k = (char)tolower((unsigned char)*k);
        }
        *eq = '\0';
        out->keys[out->nargs] = part;
        out->vals[out->nargs] = eq + 1;
        out->nargs++;
        if (out->nargs > LEX_ARG_MAX) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

int lex_find(const LexLine *line, const char *key) {
    for (int i = 0; i < line->nargs; i++) {
        if (strcmp(line->keys[i], key) == 0) {
            return i;
        }
    }
    return -1;
}

StatusCode lex_check_keys(const LexLine *line, const char *const *allowed, int nallowed) {
    for (int i = 0; i < line->nargs; i++) {
        bool known = false;
        for (int j = 0; j < nallowed; j++) {
            if (strcmp(line->keys[i], allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
        for (int j = 0; j < i; j++) {
            if (strcmp(line->keys[i], line->keys[j]) == 0) {
                return ST_BAD_ARG;
            }
        }
    }
    return ST_OK;
}

StatusCode lex_require(const LexLine *line, const char *const *keys, int nkeys) {
    for (int i = 0; i < nkeys; i++) {
        if (lex_find(line, keys[i]) < 0) {
            return ST_MISSING_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t lo, int64_t hi, int64_t *out) {
    size_t len = strlen(raw);
    size_t pos = 0;
    bool negative = false;
    if (len > 0 && (raw[0] == '+' || raw[0] == '-')) {
        negative = raw[0] == '-';
        pos = 1;
    }
    if (len == 0 || len - pos < 1 || len - pos > 12) {
        return ST_BAD_INT;
    }
    int64_t value = 0;
    for (size_t i = pos; i < len; i++) {
        if (!isdigit((unsigned char)raw[i])) {
            return ST_BAD_INT;
        }
        value = value * 10 + (int64_t)(raw[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

bool lex_id_ok(const char *raw) {
    return charset_ok(raw, ID_MAX, "_-");
}

bool lex_title_ok(const char *raw) {
    return charset_ok(raw, TITLE_MAX, "_.:-");
}

const char *lex_status_name(StatusCode code) {
    int index = (int)code;
    if (index < 0 || index >= (int)(sizeof(STATUS_NAMES) / sizeof(STATUS_NAMES[0]))) {
        return "BAD_ARG";
    }
    return STATUS_NAMES[index];
}
