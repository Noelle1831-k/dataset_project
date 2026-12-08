#include "common.h"

static bool valid_key(const char *key, size_t length) {
    size_t i;
    if (key == NULL || length == 0 || length > 16 || key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (i = 0; i < length; ++i) {
        if (!(islower((unsigned char)key[i]) || isdigit((unsigned char)key[i]) || key[i] == '_')) {
            return false;
        }
    }
    return true;
}

static bool duplicate_key(const ParsedLine *out, const char *key) {
    int i;
    for (i = 0; i < out->nopts; ++i) {
        if (strcmp(out->keys[i], key) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_split(const char *line, ParsedLine *out) {
    char work[LEX_MAX_LINE];
    char key[24];
    char *token;
    char *equal;
    size_t i;
    size_t key_length;
    if (line == NULL || out == NULL) {
        return ST_BAD_ARG;
    }
    if (strlen(line) >= sizeof(work)) {
        return ST_SYNTAX;
    }
    strcpy(work, line);
    memset(out, 0, sizeof(*out));
    token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        return ST_EMPTY;
    }
    if (strlen(token) > 16) {
        return ST_SYNTAX;
    }
    for (i = 0; token[i] != '\0'; ++i) {
        out->command[i] = (char)toupper((unsigned char)token[i]);
        if (i == 0) {
            if (!isalpha((unsigned char)out->command[i])) {
                return ST_SYNTAX;
            }
        } else if (!(isalnum((unsigned char)out->command[i]) || out->command[i] == '_')) {
            return ST_SYNTAX;
        }
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0' ||
            strchr(equal + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        key_length = (size_t)(equal - token);
        if (!valid_key(token, key_length) || strlen(equal + 1) >= sizeof(out->values[0])) {
            return ST_SYNTAX;
        }
        memcpy(key, token, key_length);
        key[key_length] = '\0';
        if (out->nopts >= LEX_MAX_OPTIONS || duplicate_key(out, key)) {
            return ST_BAD_ARG;
        }
        strcpy(out->keys[out->nopts], key);
        strcpy(out->values[out->nopts], equal + 1);
        out->nopts += 1;
    }
    return ST_OK;
}

const char *lex_value(const ParsedLine *line, const char *key) {
    int i;
    for (i = 0; i < line->nopts; ++i) {
        if (strcmp(line->keys[i], key) == 0) {
            return line->values[i];
        }
    }
    return NULL;
}

StatusCode lex_require_exact(const ParsedLine *line, const char *const *keys, size_t count) {
    size_t i;
    if ((size_t)line->nopts != count) {
        return ST_BAD_ARG;
    }
    for (i = 0; i < count; ++i) {
        if (lex_value(line, keys[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_only(const ParsedLine *line, const char *const *keys, size_t count) {
    int i;
    size_t j;
    bool found;
    for (i = 0; i < line->nopts; ++i) {
        found = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(line->keys[i], keys[j]) == 0) {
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

StatusCode lex_i64(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t i = 0;
    bool negative = false;
    uint64_t magnitude = 0;
    int64_t value;
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        i = 1;
    }
    if (raw[i] == '\0') {
        return ST_BAD_ARG;
    }
    for (; raw[i] != '\0'; ++i) {
        uint64_t digit;
        if (!isdigit((unsigned char)raw[i])) {
            return ST_BAD_ARG;
        }
        digit = (uint64_t)(raw[i] - '0');
        if (magnitude > ((uint64_t)INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        magnitude = magnitude * 10 + digit;
    }
    value = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_flag(const char *raw, bool *out) {
    int64_t value;
    StatusCode status = lex_i64(raw, 0, 1, &value);
    if (status != ST_OK) {
        return status;
    }
    *out = value == 1;
    return ST_OK;
}

StatusCode lex_identifier(const char *raw, char *out) {
    size_t i;
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    for (i = 0; raw[i] != '\0'; ++i) {
        if (!(isalnum((unsigned char)raw[i]) || raw[i] == '_' || raw[i] == '-')) {
            return ST_BAD_ARG;
        }
    }
    if (i > LEX_MAX_ID) {
        return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

const char *lex_status_text(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_SYNTAX: return "SYNTAX";
    case ST_RANGE: return "RANGE";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_UNKNOWN: return "UNKNOWN_COMMAND";
    default: return "INTERNAL";
    }
}
