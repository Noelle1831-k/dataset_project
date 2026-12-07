#include "common.h"

static bool lex_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

static bool lex_alpha(char ch)
{
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lex_name_char(char ch)
{
    return lex_alpha(ch) || lex_digit(ch) || ch == '_' || ch == '-' || ch == '.';
}

static bool lex_key_char(char ch)
{
    return (ch >= 'a' && ch <= 'z') || lex_digit(ch) || ch == '_';
}

const char *st_text(StatusCode status)
{
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOTFOUND: return "NOTFOUND";
        case ST_LOCKED: return "LOCKED";
        case ST_TRANSITION: return "TRANSITION";
        case ST_EMPTY: return "EMPTY";
    }
    return "SYNTAX";
}

const char *args_get(const Args *args, const char *key)
{
    int index;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

bool args_has(const Args *args, const char *key)
{
    return args_get(args, key) != NULL;
}

static StatusCode lex_add_arg(Args *args, const char *token, size_t length)
{
    size_t equals = (size_t)-1;
    size_t index;
    int arg_index;
    if (length >= MAX_VALUE_LEN) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; ++index) {
        if (token[index] == '=') {
            if (equals != (size_t)-1) {
                return ST_SYNTAX;
            }
            equals = index;
        }
    }
    if (equals == (size_t)-1 || equals == 0 || equals + 1 >= length) {
        return ST_SYNTAX;
    }
    if (equals >= MAX_KEY_LEN || args->count >= MAX_ARGS) {
        return ST_BAD_ARG;
    }
    if (!lex_alpha(token[0])) {
        return ST_SYNTAX;
    }
    for (index = 0; index < equals; ++index) {
        char ch = token[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        if (index == 0 ? !(ch >= 'a' && ch <= 'z') : !lex_key_char(ch)) {
            return ST_SYNTAX;
        }
        args->items[args->count].key[index] = ch;
    }
    args->items[args->count].key[equals] = '\0';
    for (arg_index = 0; arg_index < args->count; ++arg_index) {
        if (strcmp(args->items[arg_index].key, args->items[args->count].key) == 0) {
            return ST_SYNTAX;
        }
    }
    strncpy(args->items[args->count].value, token + equals + 1, length - equals - 1);
    args->items[args->count].value[length - equals - 1] = '\0';
    args->count += 1;
    return ST_OK;
}

StatusCode lex_decode(const char *line, char command[MAX_COMMAND_LEN], Args *args)
{
    const char *cursor = line;
    size_t command_length = 0;
    args->count = 0;
    if (strlen(line) > 4096) {
        return ST_SYNTAX;
    }
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_SYNTAX;
    }
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (*cursor == '=' || !lex_alpha(*cursor) || command_length + 1 >= MAX_COMMAND_LEN) {
            return ST_SYNTAX;
        }
        command[command_length] = (char)toupper((unsigned char)*cursor);
        command_length += 1;
        ++cursor;
    }
    command[command_length] = '\0';
    while (*cursor != '\0') {
        const char *start;
        size_t token_length;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        token_length = (size_t)(cursor - start);
        if (token_length >= MAX_VALUE_LEN) {
            return ST_BAD_ARG;
        }
        {
            StatusCode status = lex_add_arg(args, start, token_length);
            if (status != ST_OK) {
                return status;
            }
        }
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out)
{
    size_t index = 0;
    bool negative = false;
    bool overflow = false;
    uint64_t magnitude = 0;
    int64_t value;
    if (text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    for (; text[index] != '\0'; ++index) {
        if (!lex_digit(text[index])) {
            return ST_BAD_ARG;
        }
        if (magnitude > ((uint64_t)INT64_MAX - 9) / 10) {
            overflow = true;
        } else {
            magnitude = magnitude * 10 + (uint64_t)(text[index] - '0');
        }
    }
    if (overflow || magnitude > (uint64_t)INT64_MAX) {
        return ST_RANGE;
    }
    value = (int64_t)magnitude;
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_date(const char *text, int64_t *out)
{
    int64_t year;
    int64_t month;
    int64_t day;
    int64_t days[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (strlen(text) != 8) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < 8; ++index) {
        if (!lex_digit(text[index])) {
            return ST_BAD_ARG;
        }
    }
    year = (text[0] - '0') * 1000 + (text[1] - '0') * 100 +
           (text[2] - '0') * 10 + (text[3] - '0');
    month = (text[4] - '0') * 10 + (text[5] - '0');
    day = (text[6] - '0') * 10 + (text[7] - '0');
    if (year < 2000 || year > 2099) {
        return ST_RANGE;
    }
    if ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0) {
        days[1] = 29;
    }
    if (month < 1 || month > 12 || day < 1 || day > days[month - 1]) {
        return ST_RANGE;
    }
    *out = year * 10000 + month * 100 + day;
    return ST_OK;
}

StatusCode lex_valid_name(const char *text, size_t maximum, const char **out)
{
    size_t length = strlen(text);
    size_t index;
    if (length == 0 || length > maximum) {
        return ST_BAD_ARG;
    }
    if (!lex_alpha(text[0]) && !lex_digit(text[0])) {
        return ST_BAD_ARG;
    }
    for (index = 1; index < length; ++index) {
        if (!lex_name_char(text[index])) {
            return ST_BAD_ARG;
        }
    }
    *out = text;
    return ST_OK;
}
