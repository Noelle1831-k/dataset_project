#include "common.h"

static bool key_char(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
}

static bool word_char(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

StatusCode lex_parse(const char *raw, Line *line, bool *empty)
{
    const char *cursor = raw;
    int count = 0;
    *empty = false;
    line->nfields = 0;
    line->command[0] = '\0';
    if (strlen(raw) > 8192U) {
        return ST_SYNTAX;
    }
    while (isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        *empty = true;
        return ST_OK;
    }
    size_t length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length >= sizeof(line->command) - 1U) {
            return ST_SYNTAX;
        }
        char ch = *cursor++;
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        if (ch < 'A' || ch > 'Z') {
            return ST_SYNTAX;
        }
        line->command[length++] = ch;
    }
    line->command[length] = '\0';
    while (true) {
        while (isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= SN_MAX_FIELDS) {
            return ST_SYNTAX;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        const char *eq = memchr(start, '=', (size_t)(cursor - start));
        if (eq == NULL || eq == start) {
            return ST_SYNTAX;
        }
        for (const char *scan = eq + 1; scan < cursor; scan++) {
            if (*scan == '=') {
                return ST_SYNTAX;
            }
        }
        size_t key_len = (size_t)(eq - start);
        size_t val_len = (size_t)(cursor - eq - 1);
        if (key_len >= sizeof(line->keys[0]) || val_len == 0U ||
            val_len >= sizeof(line->vals[0])) {
            return ST_SYNTAX;
        }
        for (size_t index = 0; index < key_len; index++) {
            char ch = start[index];
            if (ch >= 'A' && ch <= 'Z') {
                ch = (char)(ch - 'A' + 'a');
            }
            if (!key_char(ch)) {
                return ST_SYNTAX;
            }
            line->keys[count][index] = ch;
        }
        line->keys[count][key_len] = '\0';
        memcpy(line->vals[count], eq + 1, val_len);
        line->vals[count][val_len] = '\0';
        for (int prior = 0; prior < count; prior++) {
            if (strcmp(line->keys[prior], line->keys[count]) == 0) {
                return ST_SYNTAX;
            }
        }
        count++;
    }
    line->nfields = count;
    return ST_OK;
}

int lex_field(const Line *line, const char *key)
{
    for (int index = 0; index < line->nfields; index++) {
        if (strcmp(line->keys[index], key) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode lex_check(const Line *line, const char *const *allowed,
                     const char *const *required)
{
    for (int index = 0; index < line->nfields; index++) {
        bool found = false;
        if (allowed != NULL) {
            for (int slot = 0; allowed[slot] != NULL; slot++) {
                if (strcmp(line->keys[index], allowed[slot]) == 0) {
                    found = true;
                    break;
                }
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    if (required != NULL) {
        for (int slot = 0; required[slot] != NULL; slot++) {
            if (lex_field(line, required[slot]) < 0) {
                return ST_BAD_ARG;
            }
        }
    }
    return ST_OK;
}

StatusCode lex_int(const Line *line, const char *key, long long minimum,
                   long long maximum, bool required, long long fallback,
                   long long *out)
{
    int found = lex_field(line, key);
    if (found < 0) {
        if (!required) {
            *out = fallback;
            return ST_OK;
        }
        return ST_BAD_ARG;
    }
    const char *text = line->vals[found];
    bool negative = text[0] == '-';
    const char *digits = negative ? text + 1 : text;
    size_t length = strlen(digits);
    if (length == 0U || length > 9U) {
        return ST_BAD_ARG;
    }
    long long value = 0;
    for (size_t index = 0; index < length; index++) {
        if (digits[index] < '0' || digits[index] > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (digits[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < minimum || value > maximum) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_word(const Line *line, const char *key, int max_len,
                    bool required, char *out)
{
    int found = lex_field(line, key);
    if (found < 0) {
        if (required) {
            return ST_BAD_ARG;
        }
        out[0] = '\0';
        return ST_OK;
    }
    const char *text = line->vals[found];
    size_t length = strlen(text);
    if (length == 0U || length > (size_t)max_len) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        if (!word_char(text[index])) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, length);
    out[length] = '\0';
    return ST_OK;
}
