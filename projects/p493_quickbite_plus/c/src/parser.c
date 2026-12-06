#include "app.h"

#include <ctype.h>

static const char *TOKEN_ALPHABET =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor) != 0) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && isspace((unsigned char)*cursor) == 0) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool valid_token(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t size = strlen(tok);
    if (size < 1 || size > MAX_TOKEN_LEN) {
        return false;
    }
    for (size_t index = 0; index < size; index += 1) {
        if (strchr(TOKEN_ALPHABET, tok[index]) == NULL) {
            return false;
        }
    }
    return true;
}

bool read_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (tok[0] == '-') {
        if (tok[1] == '\0') {
            return false;
        }
        negative = true;
        index = 1;
    }
    long long value = 0;
    for (; tok[index] != '\0'; index += 1) {
        if (tok[index] < '0' || tok[index] > '9') {
            return false;
        }
        value = value * 10 + (tok[index] - '0');
        if (value > 2000000000LL) {
            value = 2000000000LL;
        }
    }
    *out = negative ? -value : value;
    return true;
}

const char *check_int(const char *tok, int low, int high, int *value) {
    long long parsed = 0;
    if (!read_int(tok, &parsed)) {
        return "BAD_NUM";
    }
    if (parsed < (long long)low || parsed > (long long)high) {
        return "RANGE";
    }
    *value = (int)parsed;
    return NULL;
}

bool check_mode(const char *tok, char *out, size_t cap) {
    if (strcmp(tok, "PICKUP") == 0) {
        snprintf(out, cap, "%s", "PICKUP");
        return true;
    }
    if (strcmp(tok, "DELIVERY") == 0) {
        snprintf(out, cap, "%s", "DELIVERY");
        return true;
    }
    return false;
}

bool arity(int count, int low, int high) {
    if (count < low) {
        return false;
    }
    if (high > 0 && count > high) {
        return false;
    }
    return true;
}
