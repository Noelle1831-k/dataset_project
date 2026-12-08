#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_RANGE:
        return "RANGE";
    case ST_DUP:
        return "DUP";
    case ST_LIMIT:
        return "LIMIT";
    case ST_FUNDS:
        return "FUNDS";
    }
    return "SYNTAX";
}

int lex_split_line(char *line, char *tokens[], int capacity) {
    char *start = line;
    char *end = line + strlen(line);
    while (start < end && isspace((unsigned char)*start)) {
        start += 1;
    }
    while (end > start && isspace((unsigned char)*(end - 1))) {
        end -= 1;
    }
    *end = '\0';
    int count = 0;
    char *cursor = start;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            return -1;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool lex_is_command_word(const char *token) {
    if (*token == '\0') {
        return false;
    }
    for (const char *cursor = token; *cursor != '\0'; cursor += 1) {
        if (!isalpha((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-' || *cursor == '+') {
        negative = *cursor == '-';
        cursor += 1;
    }
    if (*cursor == '\0') {
        return ST_SYNTAX;
    }
    int64_t magnitude = 0;
    bool overflow = false;
    for (; *cursor != '\0'; cursor += 1) {
        if (*cursor < '0' || *cursor > '9') {
            return ST_SYNTAX;
        }
        if (!overflow) {
            magnitude = magnitude * 10 + (int64_t)(*cursor - '0');
            if (magnitude > 1000000000000000LL) {
                overflow = true;
            }
        }
    }
    if (overflow) {
        return ST_RANGE;
    }
    int64_t value = negative ? -magnitude : magnitude;
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

static bool lex_word_shape(const char *text, size_t limit) {
    size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor += 1) {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_') {
            return false;
        }
    }
    return true;
}

static StatusCode lex_copy_lower(const char *text, char *out, size_t out_size, size_t limit) {
    if (!lex_word_shape(text, limit)) {
        return ST_SYNTAX;
    }
    size_t length = strlen(text);
    if (length >= out_size) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index <= length; index += 1) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char *out, size_t out_size) {
    return lex_copy_lower(text, out, out_size, 15);
}

StatusCode lex_decode_house(const char *text, char *out, size_t out_size) {
    if (!lex_word_shape(text, 12)) {
        return ST_SYNTAX;
    }
    size_t length = strlen(text);
    if (length >= out_size) {
        return ST_SYNTAX;
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_decode_asset(const char *text, char *out, size_t out_size) {
    return lex_copy_lower(text, out, out_size, 15);
}
