#include "common.h"

const char *st_code(StatusCode code) {
    switch (code) {
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_ROLLBACK: return "ROLLBACK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_INTERNAL: return "INTERNAL";
    default: return "SYNTAX";
    }
}

static bool lex_token_ok(const char *text, size_t maximum) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length == 0 || length > maximum) return false;
    for (index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') return false;
    }
    return true;
}

StatusCode lex_parse_line(char *line, ParsedLine *parsed) {
    char *cursor = line;
    char *start = NULL;
    char *equal = NULL;
    char *end = NULL;
    size_t index = 0;
    memset(parsed, 0, sizeof(*parsed));
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
    if (*cursor == '\0' || *cursor == '\n' || *cursor == '\r') {
        parsed->blank = true;
        return ST_OK;
    }
    start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
    if (*cursor != '\0') {
        *cursor = '\0';
        cursor += 1;
    }
    if (strlen(start) >= sizeof(parsed->command)) return ST_SYNTAX;
    for (index = 0; start[index] != '\0'; index += 1) {
        unsigned char ch = (unsigned char)start[index];
        if (!isalpha(ch)) return ST_SYNTAX;
        parsed->command[index] = (char)toupper(ch);
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor == '\0') break;
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        if (parsed->pair_count >= PAIR_LIMIT) return ST_SYNTAX;
        equal = strchr(start, '=');
        if (equal == NULL || equal == start || equal[1] == '\0') return ST_SYNTAX;
        *equal = '\0';
        end = equal + 1;
        if (strlen(start) >= sizeof(parsed->pairs[0].key) ||
            strlen(end) >= sizeof(parsed->pairs[0].value)) return ST_SYNTAX;
        for (index = 0; index < (size_t)parsed->pair_count; index += 1) {
            if (strcmp(parsed->pairs[index].key, start) == 0) return ST_SYNTAX;
        }
        strcpy(parsed->pairs[parsed->pair_count].key, start);
        strcpy(parsed->pairs[parsed->pair_count].value, end);
        for (index = 0; parsed->pairs[parsed->pair_count].key[index] != '\0'; index += 1) {
            parsed->pairs[parsed->pair_count].key[index] =
                (char)tolower((unsigned char)parsed->pairs[parsed->pair_count].key[index]);
        }
        parsed->pair_count += 1;
    }
    return ST_OK;
}

bool lex_present(const ParsedLine *parsed, const char *key) {
    int index = 0;
    for (index = 0; index < parsed->pair_count; index += 1) {
        if (strcmp(parsed->pairs[index].key, key) == 0) return true;
    }
    return false;
}

const char *lex_value(const ParsedLine *parsed, const char *key) {
    int index = 0;
    for (index = 0; index < parsed->pair_count; index += 1) {
        if (strcmp(parsed->pairs[index].key, key) == 0) return parsed->pairs[index].value;
    }
    return NULL;
}

StatusCode lex_get_int(const ParsedLine *parsed, const char *key,
                       int64_t low, int64_t high, int64_t *out) {
    const char *raw = lex_value(parsed, key);
    size_t length = 0;
    size_t index = 0;
    bool negative = false;
    int64_t magnitude = 0;
    int64_t value = 0;
    if (raw == NULL) return ST_BAD_ARG;
    length = strlen(raw);
    if (length == 0 || length > 12) return ST_BAD_ARG;
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= length) return ST_BAD_ARG;
    for (; index < length; index += 1) {
        unsigned char ch = (unsigned char)raw[index];
        if (!isdigit(ch)) return ST_BAD_ARG;
        magnitude = magnitude * 10 + (int64_t)(ch - '0');
    }
    value = negative ? -magnitude : magnitude;
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_get_identifier(const ParsedLine *parsed, const char *key,
                              size_t maximum, char *out, size_t capacity) {
    const char *raw = lex_value(parsed, key);
    if (raw == NULL || !lex_token_ok(raw, maximum)) return ST_BAD_ARG;
    if (strlen(raw) + 1 > capacity) return ST_BAD_ARG;
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_ensure(const ParsedLine *parsed,
                      const char *const required[], size_t required_count,
                      const char *const optional[], size_t optional_count) {
    int index = 0;
    size_t item = 0;
    for (index = 0; index < parsed->pair_count; index += 1) {
        bool known = false;
        for (item = 0; item < required_count; item += 1) {
            if (strcmp(parsed->pairs[index].key, required[item]) == 0) known = true;
        }
        for (item = 0; item < optional_count; item += 1) {
            if (strcmp(parsed->pairs[index].key, optional[item]) == 0) known = true;
        }
        if (!known) return ST_BAD_ARG;
    }
    for (item = 0; item < required_count; item += 1) {
        if (!lex_present(parsed, required[item])) return ST_BAD_ARG;
    }
    return ST_OK;
}

const char *lex_choice(const ParsedLine *parsed, const char *key,
                       const char *const choices[], size_t choice_count,
                       const char *fallback) {
    const char *raw = lex_value(parsed, key);
    size_t index = 0;
    if (raw == NULL) return fallback;
    for (index = 0; index < choice_count; index += 1) {
        if (strcmp(raw, choices[index]) == 0) return choices[index];
    }
    return NULL;
}
