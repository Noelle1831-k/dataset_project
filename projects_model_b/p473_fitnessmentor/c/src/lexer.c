#include "common.h"

static bool lex_key_chars(const char *text) {
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        char ch = *cursor;
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
              || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

static char *lex_trim(char *text) {
    while (*text != '\0' && isspace((unsigned char)*text)) {
        ++text;
    }
    char *end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    return text;
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->arg_count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

StatusCode lex_parse(const char *line, ParsedLine *out) {
    memset(out, 0, sizeof(*out));
    char buffer[MAX_LINE + 64];
    if (strlen(line) >= sizeof(buffer)) {
        return ST_SYNTAX;
    }
    snprintf(buffer, sizeof(buffer), "%s", line);
    char *text = lex_trim(buffer);
    if (*text == '\0' || *text == '#') {
        return ST_OK;
    }
    char *token = strtok(text, " \t\r\n\v\f");
    if (token == NULL || strlen(token) >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; token[index] != '\0'; ++index) {
        out->command[index] = (char)toupper((unsigned char)token[index]);
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        if (out->arg_count >= MAX_ARGS) {
            return ST_BAD_ARG;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = token;
        char *value = equals + 1;
        if (*key == '\0' || *value == '\0' || !lex_key_chars(key)
            || strlen(key) >= sizeof(out->keys[0])
            || strlen(value) >= sizeof(out->values[0])) {
            return ST_SYNTAX;
        }
        if (lex_arg(out, key) != NULL) {
            return ST_SYNTAX;
        }
        snprintf(out->keys[out->arg_count], sizeof(out->keys[0]), "%s", key);
        snprintf(out->values[out->arg_count], sizeof(out->values[0]), "%s", value);
        out->arg_count += 1;
    }
    return ST_OK;
}

StatusCode lex_require(const ParsedLine *line, const char *const *required, int count) {
    if (line->arg_count != count) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < count; ++index) {
        if (lex_arg(line, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const ParsedLine *line, const char *key, int64_t low, int64_t high,
                   int64_t *out) {
    const char *value = lex_arg(line, key);
    if (value == NULL || *value == '\0') {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    bool negative = false;
    if (value[0] == '-') {
        negative = true;
        index = 1;
    }
    if (value[index] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t number = 0;
    for (; value[index] != '\0'; ++index) {
        char ch = value[index];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        int digit = ch - '0';
        if (number > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        number = number * 10 + digit;
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return ST_BAD_ARG;
    }
    *out = number;
    return ST_OK;
}

StatusCode lex_choice(const ParsedLine *line, const char *key,
                      const char *const *choices, int count, const char **out) {
    const char *value = lex_arg(line, key);
    if (value == NULL) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < count; ++index) {
        if (strcmp(value, choices[index]) == 0) {
            *out = value;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_id(const ParsedLine *line, const char *key, size_t maximum, const char **out) {
    const char *value = lex_arg(line, key);
    if (value == NULL || *value == '\0' || strlen(value) > maximum || !lex_key_chars(value)) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

const char *lex_code_name(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARGS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NO_MATCH: return "NO_MATCH";
        case ST_SYNTAX: return "SYNTAX";
        case ST_COMMAND: return "COMMAND";
        default: return "ERROR";
    }
}
