#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN_COMMAND: return "UNKNOWN_COMMAND";
        case ST_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_NO_BOOK: return "NO_BOOK";
        case ST_HAS_NOTES: return "HAS_NOTES";
        case ST_EMPTY_JOURNAL: return "EMPTY_JOURNAL";
        default: return "SYNTAX";
    }
}

StatusCode lex_parse(const char *line, ParsedLine *out) {
    out->status = ST_OK;
    out->blank = false;
    out->command[0] = '\0';
    out->argc = 0;
    const char *p = line;
    while (*p != '\0' && isspace((unsigned char)*p)) p++;
    if (*p == '\0' || *p == '#') {
        out->blank = true;
        return ST_OK;
    }
    const char *end = line + strlen(line);
    while (end > p && isspace((unsigned char)end[-1])) end--;
    if ((size_t)(end - p) > PARSE_LINE_CAP - 1) return ST_SYNTAX;
    char work[PARSE_LINE_CAP];
    size_t length = (size_t)(end - p);
    memcpy(work, p, length);
    work[length] = '\0';
    char *token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        out->blank = true;
        return ST_OK;
    }
    if (strlen(token) >= CMD_CAP) return ST_SYNTAX;
    for (size_t i = 0; token[i] != '\0'; i++) {
        out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    out->command[strlen(token)] = '\0';
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        if (out->argc >= ARG_CAP) return ST_ARG;
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length >= ARG_KEY_CAP || value_length >= ARG_VALUE_CAP) return ST_SYNTAX;
        for (size_t i = 0; i < key_length; i++) {
            out->args[out->argc].key[i] = (char)tolower((unsigned char)token[i]);
        }
        out->args[out->argc].key[key_length] = '\0';
        memcpy(out->args[out->argc].value, equals + 1, value_length + 1);
        for (int i = 0; i < out->argc; i++) {
            if (strcmp(out->args[i].key, out->args[out->argc].key) == 0) return ST_SYNTAX;
        }
        out->argc++;
    }
    return ST_OK;
}

bool lex_has(const ParsedLine *line, const char *key) {
    return lex_get(line, key) != NULL;
}

const char *lex_get(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->argc; i++) {
        if (strcmp(line->args[i].key, key) == 0) return line->args[i].value;
    }
    return NULL;
}

StatusCode lex_require(const ParsedLine *line, const char *key, const char **value) {
    *value = lex_get(line, key);
    return *value == NULL ? ST_ARG : ST_OK;
}

StatusCode lex_int(const char *text, int64_t *out) {
    if (text == NULL || *text == '\0') return ST_ARG;
    const char *body = text;
    bool negative = false;
    if (*body == '-') {
        negative = true;
        body++;
    }
    if (*body == '\0') return ST_ARG;
    if (body[0] == '0' && body[1] != '\0') return ST_ARG;
    int64_t number = 0;
    for (const char *p = body; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') return ST_ARG;
        number = number * 10 + (*p - '0');
        if (number > 1000000000000LL) return ST_RANGE;
    }
    *out = negative ? -number : number;
    return ST_OK;
}

StatusCode lex_id(const char *value, char prefix, char *out) {
    if (value == NULL || *value == '\0' || strlen(value) > ID_CAP - 1 || value[0] != prefix) return ST_ARG;
    if (value[1] == '\0') return ST_ARG;
    for (size_t i = 0; value[i] != '\0'; i++) {
        char ch = (char)toupper((unsigned char)value[i]);
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= '0' && ch <= '9') && ch != '_' && ch != '-') return ST_ARG;
        out[i] = ch;
    }
    out[strlen(value)] = '\0';
    return ST_OK;
}

StatusCode lex_word(const ParsedLine *line, const char *key, const char *fallback,
                    size_t limit, char *out) {
    const char *value = lex_get(line, key);
    if (value == NULL) value = fallback;
    if (value == NULL || *value == '\0' || strlen(value) > limit) return ST_ARG;
    for (const char *p = value; *p != '\0'; p++) {
        if (isspace((unsigned char)*p)) return ST_ARG;
    }
    memcpy(out, value, strlen(value) + 1);
    return ST_OK;
}

StatusCode lex_within(int64_t value, int64_t low, int64_t high) {
    return value < low || value > high ? ST_RANGE : ST_OK;
}

StatusCode lex_reject(const ParsedLine *line, const char *const *allowed, int count) {
    for (int i = 0; i < line->argc; i++) {
        bool found = false;
        for (int j = 0; j < count; j++) {
            if (strcmp(line->args[i].key, allowed[j]) == 0) found = true;
        }
        if (!found) return ST_ARG;
    }
    return ST_OK;
}

void out_add(Lines *lines, const char *text) {
    if (lines->count >= OUT_CAP) return;
    snprintf(lines->lines[lines->count], OUT_LINE_CAP, "%s", text);
    lines->count++;
}
