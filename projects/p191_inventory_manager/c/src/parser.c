#include "app.h"

const char *const ERR_ARGS = "ERR ARGS";
const char *const ERR_RANGE = "ERR RANGE";
const char *const ERR_SKU = "ERR SKU";
const char *const ERR_STATE = "ERR STATE";
const char *const ERR_CASH = "ERR CASH";
const char *const ERR_CAPACITY = "ERR CAPACITY";
const char *const ERR_NOENT = "ERR NOENT";
const char *const ERR_UNDO = "ERR UNDO";
const char *const ERR_CMD = "ERR CMD";

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize(const char *line, char tokens[][TOKEN_LEN]) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        size_t len = 0;
        while (line[index] != '\0' && !is_space(line[index])) {
            if (len + 1 < TOKEN_LEN) {
                tokens[count][len] = line[index];
                len += 1;
            }
            index += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
        if (count >= MAX_TOKENS) {
            break;
        }
    }
    return count;
}

bool parse_int(const char *text, long long *value) {
    size_t index = 0;
    bool negative = false;
    long long acc = 0;
    if (text[0] == '\0') {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
        if (acc > MAX_ABS + 1) {
            return false;
        }
        index += 1;
    }
    *value = negative ? -acc : acc;
    return true;
}

bool int_arg(const char tokens[][TOKEN_LEN], int count, int index, long long *value) {
    long long parsed = 0;
    if (index >= count) {
        return false;
    }
    if (!parse_int(tokens[index], &parsed)) {
        return false;
    }
    if (parsed < -MAX_ABS || parsed > MAX_ABS) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_sku(const char *text) {
    size_t len = strlen(text);
    if (len < 1 || len > 12) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}
