#include "common.h"

bool lex_read_line(FILE *input, char *line, size_t capacity)
{
    size_t used = 0;
    int ch;
    bool any = false;

    if (input == NULL || line == NULL || capacity < 2) {
        return false;
    }
    while ((ch = fgetc(input)) != EOF) {
        any = true;
        if (ch == '\n') {
            break;
        }
        if (used + 1 < capacity) {
            line[used++] = (char)ch;
        }
    }
    line[used] = '\0';
    return any;
}

void lex_trim(char *line)
{
    char *start = line;
    size_t length;

    if (line == NULL) {
        return;
    }
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start++;
    }
    length = strlen(start);
    while (length > 0 && isspace((unsigned char)start[length - 1])) {
        length--;
    }
    if (start != line) {
        memmove(line, start, length);
    }
    line[length] = '\0';
}

size_t lex_split(char *line, char **tokens, size_t capacity)
{
    char *cursor = line;
    size_t count = 0;

    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < capacity) {
            tokens[count] = cursor;
        }
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

Status lex_require_arity(size_t actual, size_t expected)
{
    return actual == expected ? ST_OK : ST_BAD_ARG;
}

Status lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *value)
{
    const char *cursor;
    int64_t magnitude = 0;
    bool negative = false;
    bool overflow = false;

    if (token == NULL || value == NULL || *token == '\0') {
        return ST_NUMBER;
    }
    cursor = token;
    if (*cursor == '-') {
        negative = true;
        cursor++;
        if (*cursor == '\0') {
            return ST_NUMBER;
        }
    }
    for (; *cursor != '\0'; cursor++) {
        int digit;
        if (*cursor < '0' || *cursor > '9') {
            return ST_NUMBER;
        }
        digit = *cursor - '0';
        if (!overflow) {
            if (magnitude > (INT64_MAX - digit) / 10) {
                overflow = true;
            } else {
                magnitude = magnitude * 10 + digit;
            }
        }
    }
    if (overflow) {
        return ST_RANGE;
    }
    magnitude = negative ? -magnitude : magnitude;
    if (magnitude < low || magnitude > high) {
        return ST_RANGE;
    }
    *value = magnitude;
    return ST_OK;
}

Status lex_parse_ident(const char *token, size_t maximum, char *out, size_t cap)
{
    size_t length;
    size_t i;

    if (token == NULL || *token == '\0') {
        return ST_ID;
    }
    length = strlen(token);
    if (length > maximum) {
        return ST_ID;
    }
    for (i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)token[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return maximum > ID_MAX ? ST_NAME : ST_ID;
        }
    }
    if (length >= cap) {
        return ST_ID;
    }
    memcpy(out, token, length);
    out[length] = '\0';
    return ST_OK;
}

bool lex_word_eq(const char *token, const char *upper_word)
{
    if (token == NULL || upper_word == NULL) {
        return false;
    }
    while (*token != '\0' && *upper_word != '\0') {
        if (toupper((unsigned char)*token) != *upper_word) {
            return false;
        }
        token++;
        upper_word++;
    }
    return *token == '\0' && *upper_word == '\0';
}

Status lex_parse_status(const char *token, FilterStatus *status)
{
    if (token == NULL || status == NULL) {
        return ST_STATUS;
    }
    if (lex_word_eq(token, "ANY")) {
        *status = FILTER_ANY;
        return ST_OK;
    }
    if (lex_word_eq(token, "ACTIVE")) {
        *status = FILTER_ACTIVE;
        return ST_OK;
    }
    if (lex_word_eq(token, "DOWN")) {
        *status = FILTER_DOWN;
        return ST_OK;
    }
    return ST_STATUS;
}

const char *lex_status_name(StatusCode status)
{
    switch (status) {
    case ST_BAD_ARG:
        return "ARGS";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_UNKNOWN_CMD:
        return "UNKNOWN_CMD";
    case ST_NUMBER:
        return "NUMBER";
    case ST_RANGE:
        return "RANGE";
    case ST_ID:
        return "ID";
    case ST_NAME:
        return "NAME";
    case ST_EXISTS:
        return "EXISTS";
    case ST_DOWN:
        return "DOWN";
    case ST_NO_STAMINA:
        return "NO_STAMINA";
    case ST_STATUS:
        return "STATUS";
    case ST_OK:
        break;
    }
    return "OK";
}
