#include "common.h"

const char *const SORT_ORDER[4] = {"id", "amount", "date", "merchant"};

static bool copy_text(char *out, size_t cap, const char *text) {
    size_t length = strlen(text);
    if (length + 1 > cap) {
        return false;
    }
    memcpy(out, text, length + 1);
    return true;
}

StatusCode lex_split_command(const char *line, char *command, size_t command_cap,
                             char *rest, size_t rest_cap) {
    const char *start = line;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    if (*start == '\0') {
        return ST_EMPTY;
    }
    const char *marker = start;
    while (*marker != '\0' && !isspace((unsigned char)*marker)) {
        marker++;
    }
    size_t command_length = (size_t)(marker - start);
    if (command_length + 1 > command_cap) {
        return ST_BAD_ARG;
    }
    memcpy(command, start, command_length);
    command[command_length] = '\0';
    while (*marker != '\0' && isspace((unsigned char)*marker)) {
        marker++;
    }
    if (!copy_text(rest, rest_cap, marker)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

const char *lex_get(const TokenList *tokens, const char *key) {
    int index;
    for (index = 0; index < tokens->count; index++) {
        if (strcmp(tokens->items[index].key, key) == 0) {
            return tokens->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_tokenize(const char *text, TokenList *out) {
    const char *cursor = text;
    out->count = 0;
    while (*cursor != '\0') {
        const char *start;
        const char *end;
        const char *equals = NULL;
        const char *scan;
        size_t key_length;
        size_t value_length;
        int index;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        end = cursor;
        if (out->count >= MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        for (scan = start; scan < end; scan++) {
            if (*scan == '=') {
                if (equals != NULL) {
                    return ST_SYNTAX;
                }
                equals = scan;
            }
        }
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        key_length = (size_t)(equals - start);
        value_length = (size_t)(end - equals - 1);
        if (key_length == 0 || value_length == 0 || key_length >= 32 ||
            value_length >= MAX_TOKEN) {
            return ST_SYNTAX;
        }
        memcpy(out->items[out->count].key, start, key_length);
        out->items[out->count].key[key_length] = '\0';
        memcpy(out->items[out->count].value, equals + 1, value_length);
        out->items[out->count].value[value_length] = '\0';
        for (index = 0; index < out->count; index++) {
            if (strcmp(out->items[index].key, out->items[out->count].key) == 0) {
                return ST_SYNTAX;
            }
        }
        out->count++;
    }
    return ST_OK;
}

StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = text;
    int64_t number = 0;
    if (*cursor == '\0') {
        return ST_BAD_ARG;
    }
    while (*cursor != '\0') {
        int digit;
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BAD_ARG;
        }
        digit = *cursor - '0';
        if (number > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        number = number * 10 + digit;
        cursor++;
    }
    if (number < low || number > high) {
        return ST_BAD_ARG;
    }
    *out = number;
    return ST_OK;
}

bool lex_valid_date(int64_t date) {
    int64_t year = date / 10000;
    int64_t month = (date / 100) % 100;
    int64_t day = date % 100;
    static const int lengths[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int64_t limit;
    if (month < 1 || month > 12 || day < 1) {
        return false;
    }
    limit = lengths[month - 1];
    if (month == 2 && (year % 400 == 0 || (year % 4 == 0 && year % 100 != 0))) {
        limit = 29;
    }
    return day <= limit;
}

StatusCode lex_validate_id(const char *text, char *out, size_t cap) {
    size_t index;
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; index++) {
        char character = text[index];
        bool letter = (character >= 'A' && character <= 'Z') ||
                      (character >= 'a' && character <= 'z');
        bool digit = character >= '0' && character <= '9';
        if (!letter && !digit && character != '_') {
            return ST_BAD_ARG;
        }
    }
    if (!copy_text(out, cap, text)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_validate_merchant(const char *text, char *out, size_t cap) {
    size_t index;
    size_t length = strlen(text);
    if (length == 0 || length > MAX_MERCHANT) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; index++) {
        int code = (int)text[index];
        if (code < 33 || code > 126) {
            return ST_BAD_ARG;
        }
    }
    if (!copy_text(out, cap, text)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_category(const char *text, char *out, size_t cap) {
    int index;
    for (index = 0; index < 5; index++) {
        if (strcmp(text, CATEGORY_ORDER[index]) == 0) {
            if (!copy_text(out, cap, text)) {
                return ST_BAD_ARG;
            }
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_sort(const char *text, char *out, size_t cap) {
    int index;
    for (index = 0; index < 4; index++) {
        if (strcmp(text, SORT_ORDER[index]) == 0) {
            if (!copy_text(out, cap, text)) {
                return ST_BAD_ARG;
            }
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_order(const char *text, char *out, size_t cap) {
    if (strcmp(text, "asc") != 0 && strcmp(text, "desc") != 0) {
        return ST_BAD_ARG;
    }
    if (!copy_text(out, cap, text)) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_EXISTS: return "EXISTS";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "INTERNAL";
    }
}
