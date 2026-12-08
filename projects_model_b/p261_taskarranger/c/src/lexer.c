#include "common.h"

static bool lex_upper_word(const char *text)
{
    size_t i = 0;
    if (text[0] == '\0') {
        return false;
    }
    for (i = 0; text[i] != '\0'; ++i) {
        if (text[i] < 'A' || text[i] > 'Z') {
            return false;
        }
    }
    return true;
}

static bool lex_valid_key(const char *key)
{
    bool alnum = false;
    size_t i = 0;
    for (i = 0; key[i] != '\0'; ++i) {
        char ch = key[i];
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9')) {
            alnum = true;
        } else if (ch != '_') {
            return false;
        }
    }
    return alnum;
}

StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out)
{
    size_t i = 0;
    size_t length = strlen(text);
    int64_t value = 0;
    if (length == 0 || length > 24) {
        return ST_BAD_ARG;
    }
    if (text[0] == '-') {
        i = 1;
    }
    if (i == length) {
        return ST_BAD_ARG;
    }
    for (; i < length; ++i) {
        int digit;
        if (text[i] < '0' || text[i] > '9') {
            return ST_BAD_ARG;
        }
        digit = text[i] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

const char *lex_find(const LexLine *line, const char *key)
{
    size_t i = 0;
    for (i = 0; i < line->field_count; ++i) {
        if (strcmp(line->fields[i].key, key) == 0) {
            return line->fields[i].value;
        }
    }
    return NULL;
}

StatusCode lex_tokenize(const char *line, LexLine *out)
{
    const char *cursor = line;
    char token[160];
    size_t length = 0;
    memset(out, 0, sizeof(*out));
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        out->blank = true;
        return ST_OK;
    }
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 >= sizeof(out->command)) {
            return ST_SYNTAX;
        }
        out->command[length++] = *cursor++;
    }
    out->command[length] = '\0';
    if (!lex_upper_word(out->command)) {
        return ST_SYNTAX;
    }
    while (*cursor != '\0') {
        char *equals = NULL;
        size_t key_length = 0;
        size_t value_length = 0;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= sizeof(token)) {
                return ST_SYNTAX;
            }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        equals = strchr(token, '=');
        if (equals == NULL || out->field_count >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        key_length = (size_t)(equals - token);
        value_length = length - key_length - 1;
        if (key_length == 0 || value_length == 0 ||
            key_length >= sizeof(out->fields[0].key) ||
            value_length >= sizeof(out->fields[0].value)) {
            return ST_SYNTAX;
        }
        memcpy(out->fields[out->field_count].key, token, key_length);
        out->fields[out->field_count].key[key_length] = '\0';
        memcpy(out->fields[out->field_count].value, equals + 1, value_length);
        out->fields[out->field_count].value[value_length] = '\0';
        if (!lex_valid_key(out->fields[out->field_count].key) ||
            lex_find(out, out->fields[out->field_count].key) != NULL) {
            return ST_SYNTAX;
        }
        out->field_count += 1;
    }
    return ST_OK;
}

StatusCode lex_permit(const LexLine *line, const char *const *allowed, size_t count)
{
    size_t i = 0;
    size_t j = 0;
    for (i = 0; i < line->field_count; ++i) {
        bool found = false;
        for (j = 0; j < count; ++j) {
            if (strcmp(line->fields[i].key, allowed[j]) == 0) {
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

StatusCode lex_need(const LexLine *line, const char *const *required, size_t count)
{
    size_t i = 0;
    for (i = 0; i < count; ++i) {
        if (lex_find(line, required[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_exact(const LexLine *line, const char *const *names, size_t count)
{
    StatusCode status = lex_need(line, names, count);
    if (status != ST_OK) {
        return status;
    }
    return lex_permit(line, names, count);
}

const char *st_error_name(StatusCode status)
{
    switch (status) {
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NO_HISTORY: return "NO_HISTORY";
    case ST_SYNTAX: return "SYNTAX";
    case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
    case ST_FULL: return "FULL";
    default: return "SYNTAX";
    }
}
