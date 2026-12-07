#include "app.h"

const char *err_text(Result code) {
    if (code == ERR_SYNTAX) {
        return "ERR SYNTAX";
    }
    if (code == ERR_RANGE) {
        return "ERR RANGE";
    }
    if (code == ERR_DUP) {
        return "ERR DUP";
    }
    if (code == ERR_NOTFOUND) {
        return "ERR NOTFOUND";
    }
    if (code == ERR_FULL) {
        return "ERR FULL";
    }
    if (code == ERR_EMPTY) {
        return "ERR EMPTY";
    }
    if (code == ERR_UNKNOWN) {
        return "ERR UNKNOWN";
    }
    return "ERR NONE";
}

int split_tokens(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 < TOKEN_LEN) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_integer(const char *token, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = token[0] == '-' ? 1 : 0;
    if (token[start] == '\0') {
        return 0;
    }
    for (size_t i = start; token[i] != '\0'; i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(token, &end, 10);
    if (end == NULL || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    if (value > INT_MAX) {
        *out = INT_MAX;
    } else if (value < INT_MIN) {
        *out = INT_MIN;
    } else {
        *out = (int)value;
    }
    return 1;
}

int parse_field(const char *token, int low, int high, int *out, Result *error) {
    int value = 0;
    if (!parse_integer(token, &value)) {
        *error = ERR_SYNTAX;
        return 0;
    }
    if (value < low || value > high) {
        *error = ERR_RANGE;
        return 0;
    }
    *out = value;
    *error = RES_OK;
    return 1;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        int good = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        good = good || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!good) {
            return 0;
        }
    }
    return 1;
}

int valid_name(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 32) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        int good = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        good = good || (ch >= '0' && ch <= '9');
        good = good || ch == '_' || ch == '-' || ch == '.';
        if (!good) {
            return 0;
        }
    }
    return 1;
}

int valid_status(const char *token) {
    return strcmp(token, "FREE") == 0 || strcmp(token, "MODERATE") == 0
        || strcmp(token, "HEAVY") == 0 || strcmp(token, "SEVERE") == 0;
}
