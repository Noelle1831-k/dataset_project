#include "common.h"

void lex_error(Error *err, const char *code) {
    if (err != NULL) {
        snprintf(err->code, sizeof(err->code), "%s", code);
    }
}

bool lex_parse_line(const char *raw, ParsedLine *line, Error *err) {
    const char *start = raw;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    size_t length = strlen(start);
    while (length > 0 && isspace((unsigned char)start[length - 1])) {
        length--;
    }
    memset(line, 0, sizeof(*line));
    if (length == 0) {
        line->blank = true;
        return true;
    }
    if (length > 240) {
        lex_error(err, "SYNTAX");
        return false;
    }
    char work[241];
    memcpy(work, start, length);
    work[length] = '\0';
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) {
        line->blank = true;
        return true;
    }
    if (strlen(token) >= sizeof(line->command)) {
        lex_error(err, "SYNTAX");
        return false;
    }
    for (size_t i = 0; token[i] != '\0'; i++) {
        if (token[i] < 'A' || token[i] > 'Z') {
            lex_error(err, "SYNTAX");
            return false;
        }
    }
    snprintf(line->command, sizeof(line->command), "%s", token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (line->count >= LEX_MAX_TOKENS) {
            lex_error(err, "SYNTAX");
            return false;
        }
        char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) {
            lex_error(err, "SYNTAX");
            return false;
        }
        *eq = '\0';
        const char *key = token;
        const char *value = eq + 1;
        if (strlen(key) >= LEX_MAX_KEY || strlen(value) >= LEX_MAX_VALUE) {
            lex_error(err, "SYNTAX");
            return false;
        }
        if (strlen(key) == 0) {
            lex_error(err, "SYNTAX");
            return false;
        }
        for (size_t i = 0; key[i] != '\0'; i++) {
            if (!((key[i] >= 'a' && key[i] <= 'z') || key[i] == '_')) {
                lex_error(err, "SYNTAX");
                return false;
            }
        }
        for (int i = 0; i < line->count; i++) {
            if (strcmp(line->keys[i], key) == 0) {
                lex_error(err, "SYNTAX");
                return false;
            }
        }
        snprintf(line->keys[line->count], LEX_MAX_KEY, "%s", key);
        snprintf(line->values[line->count], LEX_MAX_VALUE, "%s", value);
        line->count++;
    }
    return true;
}

bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *out, Error *err) {
    size_t start = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        start = 1;
    }
    if (raw[start] == '\0') {
        lex_error(err, "ARG");
        return false;
    }
    int64_t value = 0;
    for (size_t i = start; raw[i] != '\0'; i++) {
        if (raw[i] < '0' || raw[i] > '9') {
            lex_error(err, "ARG");
            return false;
        }
        value = value * 10 + (raw[i] - '0');
        if (value > 2147483647LL) {
            lex_error(err, "ARG");
            return false;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        lex_error(err, "RANGE");
        return false;
    }
    *out = value;
    return true;
}

bool lex_token(const char *raw, size_t low, size_t high, char *out, Error *err) {
    size_t length = strlen(raw);
    if (length < low || length > high) {
        lex_error(err, "ARG");
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = raw[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            lex_error(err, "ARG");
            return false;
        }
    }
    memcpy(out, raw, length + 1);
    return true;
}

bool lex_has(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->count; i++) {
        if (strcmp(line->keys[i], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->count; i++) {
        if (strcmp(line->keys[i], key) == 0) {
            return line->values[i];
        }
    }
    return NULL;
}

bool lex_require(const ParsedLine *line, const char **required, int required_count,
                 const char **optional, int optional_count, Error *err) {
    for (int i = 0; i < line->count; i++) {
        bool allowed = false;
        for (int j = 0; j < required_count; j++) {
            if (strcmp(line->keys[i], required[j]) == 0) {
                allowed = true;
            }
        }
        for (int j = 0; j < optional_count; j++) {
            if (strcmp(line->keys[i], optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            lex_error(err, "SYNTAX");
            return false;
        }
    }
    for (int j = 0; j < required_count; j++) {
        if (!lex_has(line, required[j])) {
            lex_error(err, "ARG");
            return false;
        }
    }
    return true;
}
