#include "common.h"

const char *st_text(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN_CMD";
        case ST_NO_INIT: return "NO_INIT";
        case ST_BOUNDS: return "BOUNDS";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_STATE: return "STATE";
        case ST_OCCUPIED: return "OCCUPIED";
        case ST_BUDGET: return "BUDGET";
        case ST_EMPTY: return "EMPTY";
        case ST_CAPACITY: return "CAPACITY";
        default: return "SYNTAX";
    }
}

StatusCode lex_parse(const char *text, LexLine *out, bool *is_blank) {
    char buffer[MAX_LINE];
    char *p = buffer;
    char *token;
    *is_blank = false;
    snprintf(buffer, sizeof(buffer), "%s", text);
    while (*p != '\0' && isspace((unsigned char)*p)) {
        ++p;
    }
    if (*p == '\0' || *p == '#') {
        *is_blank = true;
        return ST_OK;
    }
    char *end = p + strlen(p);
    while (end > p && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    out->argc = 0;
    token = strtok(p, " \t\r\n");
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (size_t i = 0; out->command[i] != '\0'; ++i) {
        out->command[i] = (char)toupper((unsigned char)out->command[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (strlen(key) >= MAX_KEY || strlen(value) >= MAX_VALUE ||
            out->argc >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        for (size_t i = 0; key[i] != '\0'; ++i) {
            char lower = (char)tolower((unsigned char)key[i]);
            if (!isalnum((unsigned char)lower) && lower != '_') {
                return ST_SYNTAX;
            }
            out->keys[out->argc][i] = lower;
        }
        out->keys[out->argc][strlen(key)] = '\0';
        for (int i = 0; i < out->argc; ++i) {
            if (strcmp(out->keys[i], out->keys[out->argc]) == 0) {
                return ST_SYNTAX;
            }
        }
        snprintf(out->values[out->argc], MAX_VALUE, "%s", value);
        ++out->argc;
    }
    return ST_OK;
}

const char *lex_get(const LexLine *line, const char *key) {
    for (int i = 0; i < line->argc; ++i) {
        if (strcmp(line->keys[i], key) == 0) {
            return line->values[i];
        }
    }
    return NULL;
}

bool lex_has(const LexLine *line, const char *key) {
    return lex_get(line, key) != NULL;
}

StatusCode lex_require_exact(const LexLine *line,
                             const char *const *keys, size_t count) {
    if ((size_t)line->argc != count) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; i < count; ++i) {
        if (!lex_has(line, keys[i])) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_reject_args(const LexLine *line) {
    return line->argc == 0 ? ST_OK : ST_SYNTAX;
}

StatusCode lex_int_arg(const LexLine *line, const char *key,
                       int64_t low, int64_t high, int64_t *out) {
    const char *text = lex_get(line, key);
    if (text == NULL || *text == '\0' || strlen(text) > 12) {
        return ST_SYNTAX;
    }
    size_t start = (text[0] == '+' || text[0] == '-') ? 1 : 0;
    if (start == strlen(text)) {
        return ST_SYNTAX;
    }
    for (size_t i = start; text[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)text[i])) {
            return ST_SYNTAX;
        }
    }
    errno = 0;
    char *end = NULL;
    int64_t value = (int64_t)strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0' ||
        value < low || value > high) {
        return ST_BOUNDS;
    }
    *out = value;
    return ST_OK;
}

bool lex_valid_id(const char *text) {
    if (text == NULL || *text == '\0' || strlen(text) > MAX_ID) {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!isalnum((unsigned char)*p) && *p != '_' && *p != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_id_arg(const LexLine *line, const char *key, const char **out) {
    const char *text = lex_get(line, key);
    if (!lex_valid_id(text)) {
        return ST_BOUNDS;
    }
    *out = text;
    return ST_OK;
}

StatusCode lex_kind_arg(const LexLine *line, const char *key, Kind *out) {
    const char *text = lex_get(line, key);
    char upper[MAX_VALUE];
    if (text == NULL) {
        return ST_SYNTAX;
    }
    snprintf(upper, sizeof(upper), "%s", text);
    for (size_t i = 0; upper[i] != '\0'; ++i) {
        upper[i] = (char)toupper((unsigned char)upper[i]);
    }
    if (strcmp(upper, "TILE") == 0) {
        *out = KIND_TILE;
        return ST_OK;
    }
    if (strcmp(upper, "BONUS") == 0) {
        *out = KIND_BONUS;
        return ST_OK;
    }
    if (strcmp(upper, "TRAP") == 0) {
        *out = KIND_TRAP;
        return ST_OK;
    }
    return ST_BOUNDS;
}
