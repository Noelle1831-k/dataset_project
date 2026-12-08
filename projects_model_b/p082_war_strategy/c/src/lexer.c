#include "common.h"

const char *status_name(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_BAD_RANGE: return "BAD_RANGE";
        case ST_BAD_TYPE: return "BAD_TYPE";
        case ST_BAD_SYNTAX: return "BAD_SYNTAX";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_INTERNAL: return "INTERNAL";
    }
    return "INTERNAL";
}

StatusCode lex_parse_line(const char *text, ParsedLine *line) {
    char work[4096];
    line->present = false;
    line->argc = 0;
    if (strlen(text) >= sizeof(work)) {
        return ST_BAD_SYNTAX;
    }
    strncpy(work, text, sizeof(work) - 1);
    work[sizeof(work) - 1] = '\0';
    char *token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        return ST_OK;
    }
    if (strlen(token) >= ARG_KEY_CAP) {
        return ST_BAD_ARG;
    }
    strcpy(line->command, token);
    line->present = true;
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *marker;
        char *second;
        size_t key_len;
        size_t value_len;
        if (strlen(token) >= ARG_VALUE_CAP || line->argc >= MAX_ARGS) {
            return ST_BAD_SYNTAX;
        }
        marker = strchr(token, '=');
        if (marker == NULL || marker == token) {
            return ST_BAD_SYNTAX;
        }
        second = strchr(marker + 1, '=');
        value_len = strlen(marker + 1);
        if (second != NULL || value_len == 0) {
            return ST_BAD_SYNTAX;
        }
        key_len = (size_t)(marker - token);
        if (key_len >= ARG_KEY_CAP || value_len >= ARG_VALUE_CAP) {
            return ST_BAD_SYNTAX;
        }
        for (int index = 0; index < line->argc; ++index) {
            if (strlen(line->args[index].key) == key_len
                && strncmp(line->args[index].key, token, key_len) == 0) {
                return ST_BAD_ARG;
            }
        }
        memcpy(line->args[line->argc].key, token, key_len);
        line->args[line->argc].key[key_len] = '\0';
        strcpy(line->args[line->argc].value, marker + 1);
        line->argc += 1;
    }
    return ST_OK;
}

int lex_find_arg(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->argc; ++index) {
        if (strcmp(line->args[index].key, key) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode lex_decode_int(const char *value, int64_t low, int64_t high,
                          int64_t *out) {
    size_t start;
    char *end = NULL;
    long long parsed;
    if (value == NULL || value[0] == '\0') {
        return ST_BAD_TYPE;
    }
    start = value[0] == '-' ? 1 : 0;
    if (value[start] == '\0') {
        return ST_BAD_TYPE;
    }
    for (size_t index = start; value[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)value[index])) {
            return ST_BAD_TYPE;
        }
    }
    parsed = strtoll(value, &end, 10);
    if (end == NULL || end[0] != '\0') {
        return ST_BAD_TYPE;
    }
    if (parsed < low || parsed > high) {
        return ST_BAD_RANGE;
    }
    *out = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_optional_int(const ParsedLine *line, const char *key,
                            int64_t fallback, int64_t low, int64_t high,
                            int64_t *out) {
    int index = lex_find_arg(line, key);
    if (index < 0) {
        *out = fallback;
        return ST_OK;
    }
    return lex_decode_int(line->args[index].value, low, high, out);
}

StatusCode lex_required_int(const ParsedLine *line, const char *key,
                            int64_t low, int64_t high, int64_t *out) {
    int index = lex_find_arg(line, key);
    if (index < 0) {
        return ST_BAD_ARG;
    }
    return lex_decode_int(line->args[index].value, low, high, out);
}

StatusCode lex_text_arg(const ParsedLine *line, const char *key,
                        char *out, size_t capacity) {
    int index = lex_find_arg(line, key);
    const char *value;
    size_t length;
    if (index < 0) {
        return ST_BAD_ARG;
    }
    value = line->args[index].value;
    length = strlen(value);
    if (length == 0 || length > 16 || length >= capacity) {
        return ST_BAD_ARG;
    }
    for (size_t offset = 0; offset < length; ++offset) {
        char character = value[offset];
        if (!isalnum((unsigned char)character) && character != '_') {
            return ST_BAD_ARG;
        }
    }
    strcpy(out, value);
    return ST_OK;
}

StatusCode lex_allow_only(const ParsedLine *line,
                          const char *const *allowed, int allowed_count) {
    for (int arg = 0; arg < line->argc; ++arg) {
        bool found = false;
        for (int index = 0; index < allowed_count; ++index) {
            if (strcmp(line->args[arg].key, allowed[index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
