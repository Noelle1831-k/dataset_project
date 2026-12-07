#include "common.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool key_is_valid(const char *key) {
    if (key[0] < 'a' || key[0] > 'z') {
        return false;
    }
    for (size_t index = 1; key[index] != '\0'; ++index) {
        char ch = key[index];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_line(const char *raw, ParsedLine *out) {
    out->name[0] = '\0';
    out->count = 0;
    const char *begin = raw;
    while (*begin != '\0' && is_space(*begin)) {
        begin += 1;
    }
    const char *finish = begin + strlen(begin);
    while (finish > begin && is_space(finish[-1])) {
        finish -= 1;
    }
    size_t length = (size_t)(finish - begin);
    if (length == 0) {
        return ST_OK;
    }
    if (length > MAX_LINE) {
        return ST_SYNTAX;
    }
    char work[MAX_LINE + 1];
    memcpy(work, begin, length);
    work[length] = '\0';
    char *tokens[MAX_TOKENS + 1];
    int count = 0;
    char *cursor = work;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    if (count == 0) {
        return ST_OK;
    }
    for (const char *ch = tokens[0]; *ch != '\0'; ++ch) {
        if (*ch < 'A' || *ch > 'Z') {
            return ST_SYNTAX;
        }
    }
    snprintf(out->name, sizeof(out->name), "%s", tokens[0]);
    for (int index = 1; index < count; ++index) {
        char *item = tokens[index];
        char *equals = strchr(item, '=');
        if (equals == NULL || equals == item || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        if (strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = item;
        const char *value = equals + 1;
        if (!key_is_valid(key)) {
            return ST_SYNTAX;
        }
        for (int prior = 0; prior < out->count; ++prior) {
            if (strcmp(out->keys[prior], key) == 0) {
                return ST_SYNTAX;
            }
        }
        snprintf(out->keys[out->count], sizeof(out->keys[0]), "%s", key);
        snprintf(out->values[out->count], sizeof(out->values[0]), "%s", value);
        out->count += 1;
    }
    return ST_OK;
}

bool lex_has(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_value(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

StatusCode lex_int(const char *value, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(value);
    if (length == 0 || length > 12) {
        return ST_BAD_ARG;
    }
    size_t start = 0;
    if (value[0] == '-') {
        if (length == 1) {
            return ST_BAD_ARG;
        }
        start = 1;
    }
    for (size_t index = start; index < length; ++index) {
        if (value[index] < '0' || value[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    long long number = strtoll(value, NULL, 10);
    if (number < low || number > high) {
        return ST_BAD_ARG;
    }
    *out = (int64_t)number;
    return ST_OK;
}

StatusCode lex_id(const char *value, char *out, size_t cap) {
    size_t length = strlen(value);
    if (length < 1 || length > 24) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = value[index];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, cap, "%s", value);
    return ST_OK;
}

StatusCode lex_lang(const char *value, char *out, size_t cap) {
    size_t length = strlen(value);
    if (length < 2 || length > 4) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        if (value[index] < 'A' || value[index] > 'Z') {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, cap, "%s", value);
    return ST_OK;
}

StatusCode lex_text(const char *value, char *out, size_t cap) {
    size_t length = strlen(value);
    if (length < 1 || length > 48) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        int code = (int)(unsigned char)value[index];
        if (code < 33 || code > 126) {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, cap, "%s", value);
    return ST_OK;
}

StatusCode lex_choice(const char *value, const char *const *choices, int count) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(value, choices[index]) == 0) {
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

const char *lex_status_name(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_DUP: return "DUP";
        case ST_LIMIT: return "LIMIT";
        case ST_RANGE: return "RANGE";
        default: return "STATE";
    }
}
