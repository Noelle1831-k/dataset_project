#include "common.h"

LexLine lex_split_line(const char *line) {
    LexLine result;
    char buffer[513];
    int count = 0;
    char *cursor;
    memset(&result, 0, sizeof(result));
    size_t length = strlen(line);
    if (length > 512) {
        return result;
    }
    memcpy(buffer, line, length + 1);
    if (length > 0 && buffer[length - 1] == '\r') {
        buffer[length - 1] = '\0';
    }
    cursor = buffer;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= MAX_TOKENS) {
            return result;
        }
        char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t token_length = (size_t)(cursor - start);
        if (token_length >= TOKEN_CAP) {
            return result;
        }
        memcpy(result.tokens[count], start, token_length);
        result.tokens[count][token_length] = '\0';
        count++;
    }
    result.ok = true;
    result.count = count;
    return result;
}

bool lex_parse_int(const char *token, int64_t *out) {
    size_t index = 0;
    bool negative;
    int64_t value = 0;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    negative = token[0] == '-';
    if (negative) {
        index = 1;
        if (token[index] == '\0') {
            return false;
        }
    }
    for (; token[index] != '\0'; index++) {
        int digit;
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
        digit = token[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

KeyValue lex_parse_key_value(const char *token) {
    KeyValue result;
    const char *equal;
    size_t key_length;
    size_t value_length;
    int i;
    memset(&result, 0, sizeof(result));
    equal = strchr(token, '=');
    if (equal == NULL || strchr(equal + 1, '=') != NULL) {
        return result;
    }
    key_length = (size_t)(equal - token);
    value_length = strlen(equal + 1);
    if (key_length == 0 || value_length == 0 || key_length >= TOKEN_CAP
        || value_length >= TOKEN_CAP) {
        return result;
    }
    memcpy(result.key, token, key_length);
    result.key[key_length] = '\0';
    memcpy(result.value, equal + 1, value_length + 1);
    for (i = 0; result.key[i] != '\0'; i++) {
        result.key[i] = (char)tolower((unsigned char)result.key[i]);
    }
    result.ok = true;
    return result;
}

bool lex_valid_identifier(const char *token) {
    size_t length;
    size_t i;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    for (i = 0; i < length; i++) {
        char ch = token[i];
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool lex_valid_title(const char *token) {
    size_t length;
    size_t i;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length < 1 || length > 24) {
        return false;
    }
    for (i = 0; i < length; i++) {
        char ch = token[i];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "EXISTS";
        case ST_LIMIT: return "LIMIT";
        case ST_STATE: return "STATE";
        default: return "";
    }
}
