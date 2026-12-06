#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

char *trim_text(char *text) {
    size_t len = strlen(text);
    size_t begin = 0;
    while (begin < len && is_space(text[begin])) {
        begin += 1;
    }
    size_t end = len;
    while (end > begin && is_space(text[end - 1])) {
        end -= 1;
    }
    size_t shift = 0;
    while (begin + shift < end) {
        text[shift] = text[begin + shift];
        shift += 1;
    }
    text[shift] = '\0';
    return text;
}

int tokenize(const char *line, TokenList *out) {
    char text[LINE_SIZE];
    size_t len = strlen(line);
    if (len >= LINE_SIZE) {
        len = LINE_SIZE - 1;
    }
    size_t i = 0;
    while (i < len) {
        text[i] = line[i];
        i += 1;
    }
    text[len] = '\0';
    trim_text(text);
    out->count = 0;
    size_t index = 0;
    size_t start = 0;
    while (index <= strlen(text)) {
        if (text[index] == ' ' || text[index] == '\0') {
            if (index > start && out->count < TOKEN_COUNT) {
                size_t width = index - start;
                if (width >= TOKEN_SIZE) {
                    width = TOKEN_SIZE - 1;
                }
                size_t k = 0;
                while (k < width) {
                    out->items[out->count][k] = text[start + k];
                    k += 1;
                }
                out->items[out->count][width] = '\0';
                out->count += 1;
            }
            start = index + 1;
        }
        if (text[index] == '\0') {
            break;
        }
        index += 1;
    }
    return out->count;
}

bool parse_integer(const char *token, long long *value) {
    char text[TOKEN_SIZE];
    size_t len = strlen(token);
    if (len >= TOKEN_SIZE) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        text[i] = token[i];
        i += 1;
    }
    text[len] = '\0';
    trim_text(text);
    if (text[0] == '\0') {
        return false;
    }
    long long sign = 1;
    size_t index = 0;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long acc = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2000000000LL) {
            return false;
        }
        index += 1;
    }
    *value = sign * acc;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool parse_args(const TokenList *tokens, int wanted, long long *values) {
    if (tokens->count != wanted + 1) {
        return false;
    }
    int index = 1;
    while (index < tokens->count) {
        long long number = 0;
        if (!parse_integer(tokens->items[index], &number)) {
            return false;
        }
        values[index - 1] = number;
        index += 1;
    }
    return true;
}

const char *config_error(long long sides, long long dice, long long levels) {
    if (!in_range(sides, MIN_SIDES, MAX_SIDES)) {
        return "BAD_RANGE";
    }
    if (!in_range(dice, 1, MAX_DICE)) {
        return "BAD_RANGE";
    }
    if (!in_range(levels, 0, MAX_LEVELS)) {
        return "BAD_RANGE";
    }
    return NULL;
}
