#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_BAD_ARG: return "ERR BAD_ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_CYCLE: return "ERR CYCLE";
        case ST_CAPACITY: return "ERR CAPACITY";
        case ST_UNKNOWN: return "ERR UNKNOWN_CMD";
        case ST_OK: break;
    }
    return "OK";
}

int lex_valid_id(const char *text) {
    size_t i;
    if (text == NULL) {
        return 0;
    }
    if (strlen(text) == 0 || strlen(text) > MAX_ID) {
        return 0;
    }
    for (i = 0; text[i] != '\0'; ++i) {
        char ch = text[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-' && ch != '.' && ch != '/') {
            return 0;
        }
    }
    return 1;
}

int lex_decode_int(const char *text, int64_t maximum, int64_t *out) {
    int64_t value = 0;
    size_t i;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    for (i = 0; text[i] != '\0'; ++i) {
        int64_t digit;
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        digit = (int64_t)(text[i] - '0');
        if (value > (maximum - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
    }
    *out = value;
    return 1;
}

static int lex_parse_token(char *token, LineScan *scan) {
    char *equals = strchr(token, '=');
    char *second;
    int i;
    if (equals == NULL || equals == token) {
        return 0;
    }
    second = strchr(equals + 1, '=');
    if (second != NULL) {
        return 0;
    }
    if (scan->argc >= MAX_ARGS) {
        return 0;
    }
    if ((size_t)(equals - token) >= sizeof(scan->args[0].key) ||
        strlen(equals + 1) >= sizeof(scan->args[0].value)) {
        return 0;
    }
    for (i = 0; token[i] != '='; ++i) {
        char ch = token[i];
        if (!(ch >= 'a' && ch <= 'z') && ch != '_') {
            return 0;
        }
    }
    for (i = 0; i < scan->argc; ++i) {
        if (strncmp(scan->args[i].key, token, (size_t)(equals - token)) == 0 &&
            scan->args[i].key[equals - token] == '\0') {
            return 0;
        }
    }
    memcpy(scan->args[scan->argc].key, token, (size_t)(equals - token));
    scan->args[scan->argc].key[equals - token] = '\0';
    strcpy(scan->args[scan->argc].value, equals + 1);
    scan->argc += 1;
    return 1;
}

void lex_scan_line(const char *line, LineScan *scan) {
    char work[MAX_LINE];
    char *cursor;
    scan->command[0] = '\0';
    scan->argc = 0;
    scan->status = ST_OK;
    if (strlen(line) >= sizeof(work)) {
        scan->status = ST_SYNTAX;
        return;
    }
    strcpy(work, line);
    cursor = work;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return;
    }
    {
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if ((size_t)(cursor - start) >= sizeof(scan->command)) {
            scan->status = ST_SYNTAX;
            return;
        }
        memcpy(scan->command, start, (size_t)(cursor - start));
        scan->command[cursor - start] = '\0';
    }
    while (*cursor != '\0') {
        char *start;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
        if (!lex_parse_token(start, scan)) {
            scan->status = ST_SYNTAX;
            return;
        }
    }
}

const Arg *lex_arg(const LineScan *scan, const char *key) {
    int i;
    for (i = 0; i < scan->argc; ++i) {
        if (strcmp(scan->args[i].key, key) == 0) {
            return &scan->args[i];
        }
    }
    return NULL;
}

const char *lex_arg_or(const LineScan *scan, const char *key, const char *fallback) {
    const Arg *arg = lex_arg(scan, key);
    return arg == NULL ? fallback : arg->value;
}

StatusCode lex_require_keys(const LineScan *scan,
                            const char *const *required, int nreq,
                            const char *const *optional, int nopt) {
    int i;
    int j;
    for (i = 0; i < scan->argc; ++i) {
        int allowed = 0;
        for (j = 0; j < nreq; ++j) {
            if (strcmp(scan->args[i].key, required[j]) == 0) {
                allowed = 1;
            }
        }
        for (j = 0; j < nopt; ++j) {
            if (strcmp(scan->args[i].key, optional[j]) == 0) {
                allowed = 1;
            }
        }
        if (!allowed) {
            return ST_SYNTAX;
        }
    }
    for (j = 0; j < nreq; ++j) {
        if (lex_arg(scan, required[j]) == NULL) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
