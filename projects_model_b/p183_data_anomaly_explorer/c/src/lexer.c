#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_SYNTAX: return "SYNTAX";
        case ST_FULL: return "FULL";
    }
    return "BAD_ARG";
}

StatusCode lex_line(const char *line, Lexed *out) {
    char work[MAX_FIELD];
    size_t length = strlen(line);
    if (length >= sizeof(work)) return ST_SYNTAX;
    memcpy(work, line, length + 1);
    char *start = work;
    while (*start != '\0' && isspace((unsigned char)*start)) start++;
    char *end = work + strlen(work);
    while (end > start && isspace((unsigned char)end[-1])) end--;
    *end = '\0';
    if (*start == '\0') return ST_SYNTAX;

    int count = 0;
    char *cursor = start;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        char *token = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor++;
        size_t token_length = (size_t)(cursor - token);
        if (count == 0) {
            if (token_length == 0 || token_length >= sizeof(out->command)) return ST_SYNTAX;
            for (size_t index = 0; index < token_length; index++) {
                unsigned char ch = (unsigned char)token[index];
                if (!isalpha(ch)) return ST_SYNTAX;
                out->command[index] = (char)toupper(ch);
            }
            out->command[token_length] = '\0';
        } else {
            if (count > MAX_FIELDS || token_length >= MAX_FIELD) return ST_SYNTAX;
            memcpy(out->fields[count - 1], token, token_length);
            out->fields[count - 1][token_length] = '\0';
        }
        count++;
    }
    if (count < 1 || count - 1 > MAX_FIELDS) return ST_SYNTAX;
    out->field_count = count - 1;
    return ST_OK;
}

StatusCode lex_parse_pairs(const Lexed *lexed, Args *out) {
    out->count = 0;
    for (int index = 0; index < lexed->field_count; index++) {
        const char *field = lexed->fields[index];
        const char *equals = strchr(field, '=');
        if (equals == NULL || equals == field || equals[1] == '\0') return ST_SYNTAX;
        if (strchr(equals + 1, '=') != NULL) return ST_SYNTAX;
        size_t key_length = (size_t)(equals - field);
        if (key_length == 0 || key_length >= 32) return ST_SYNTAX;
        for (int prior = 0; prior < out->count; prior++) {
            if (strlen(out->keys[prior]) == key_length &&
                strncmp(out->keys[prior], field, key_length) == 0) {
                return ST_SYNTAX;
            }
        }
        for (size_t position = 0; position < key_length; position++) {
            out->keys[out->count][position] =
                (char)tolower((unsigned char)field[position]);
        }
        out->keys[out->count][key_length] = '\0';
        size_t value_length = strlen(equals + 1);
        if (value_length >= MAX_FIELD) return ST_SYNTAX;
        memcpy(out->values[out->count], equals + 1, value_length + 1);
        out->count++;
    }
    return ST_OK;
}

const char *args_get(const Args *args, const char *key) {
    for (int index = 0; index < args->count; index++) {
        if (strcmp(args->keys[index], key) == 0) return args->values[index];
    }
    return NULL;
}

bool args_has(const Args *args, const char *key) {
    return args_get(args, key) != NULL;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor++;
    }
    if (*cursor == '\0') return ST_BAD_ARG;
    int64_t value = 0;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) return ST_BAD_ARG;
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) return ST_BAD_ARG;
        value = value * 10 + digit;
        cursor++;
    }
    if (negative) value = -value;
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char *out) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) return ST_BAD_ARG;
    for (size_t index = 0; index < length; index++) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '-' && ch != '_') return ST_BAD_ARG;
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_decode_values(const char *text, int64_t *values, int *count) {
    char chunk[MAX_FIELD];
    const char *cursor = text;
    int found = 0;
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (length == 0 || length >= sizeof(chunk)) return ST_BAD_ARG;
        memcpy(chunk, cursor, length);
        chunk[length] = '\0';
        int64_t value = 0;
        if (lex_decode_int(chunk, 0, 1000000, &value) != ST_OK) return ST_BAD_ARG;
        if (found >= MAX_POINTS) return ST_BAD_ARG;
        values[found++] = value;
        if (comma == NULL) break;
        cursor = comma + 1;
    }
    if (found < 1 || found > MAX_POINTS) return ST_BAD_ARG;
    *count = found;
    return ST_OK;
}
