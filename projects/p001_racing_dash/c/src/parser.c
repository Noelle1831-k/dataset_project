#include "app.h"

const char *error_code(int code) {
    switch (code) {
        case DASH_SYNTAX:
            return "ERR SYNTAX";
        case DASH_ARG:
            return "ERR ARG";
        case DASH_RANGE:
            return "ERR RANGE";
        case DASH_DUP_ID:
            return "ERR DUP_ID";
        case DASH_NO_CAR:
            return "ERR NO_CAR";
        case DASH_NO_RACE:
            return "ERR NO_RACE";
        case DASH_NO_UNDO:
            return "ERR NO_UNDO";
        case DASH_CAPACITY:
            return "ERR RANGE";
        default:
            return "ERR UNKNOWN";
    }
}

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool is_int_token(const char *token) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return false;
    }
    for (size_t i = start; token[i] != '\0'; i += 1) {
        if (!isdigit((unsigned char)token[i])) {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > MAX_PATH_CHARS) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        unsigned char ch = (unsigned char)token[i];
        bool ok = isalnum(ch) != 0 || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

int parse_ranged(const char *token, int lo, int hi, int *value) {
    if (!is_int_token(token)) {
        return DASH_SYNTAX;
    }
    long long parsed = strtoll(token, NULL, 10);
    if (parsed < (long long)lo || parsed > (long long)hi) {
        return DASH_RANGE;
    }
    *value = (int)parsed;
    return DASH_OK;
}
