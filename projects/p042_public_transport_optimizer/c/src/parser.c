#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    if (ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

int tokenize_line(const char *line, Tokens *tokens) {
    tokens->count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        size_t start = index;
        while (line[index] != '\0' && !is_space_char(line[index])) {
            index += 1;
        }
        size_t length = index - start;
        if (length >= TOKEN_LEN) {
            length = TOKEN_LEN - 1;
        }
        if (tokens->count >= MAX_TOKEN) {
            return 0;
        }
        memcpy(tokens->tokens[tokens->count], line + start, length);
        tokens->tokens[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return 1;
}

bool is_comment(const Tokens *tokens) {
    if (tokens->count == 0) {
        return false;
    }
    return tokens->tokens[0][0] == '#';
}

bool parse_integer(const char *token, int *value) {
    size_t length = strlen(token);
    if (length == 0 || length > 9) {
        return false;
    }
    int result = 0;
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
    }
    *value = result;
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > ID_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool inside = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!inside) {
            return false;
        }
    }
    return true;
}

void upper_copy(const char *source, char *target, size_t target_size) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < target_size) {
        char ch = source[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        target[index] = ch;
        index += 1;
    }
    target[index] = '\0';
}

int criterion_from_text(const char *text) {
    if (strcmp(text, "TIME") == 0) {
        return CRIT_TIME;
    }
    if (strcmp(text, "FARE") == 0) {
        return CRIT_FARE;
    }
    if (strcmp(text, "DIST") == 0) {
        return CRIT_DIST;
    }
    return -1;
}

int metric_from_text(const char *text) {
    if (strcmp(text, "OUT") == 0) {
        return METRIC_OUT;
    }
    if (strcmp(text, "IN") == 0) {
        return METRIC_IN;
    }
    if (strcmp(text, "REACH") == 0) {
        return METRIC_REACH;
    }
    return -1;
}
