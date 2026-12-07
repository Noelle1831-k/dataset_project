#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    size_t cursor = 0;
    while (line[cursor] != '\0') {
        while (line[cursor] != '\0' && is_space(line[cursor])) {
            cursor += 1;
        }
        if (line[cursor] == '\0') {
            break;
        }
        size_t start = cursor;
        while (line[cursor] != '\0' && !is_space(line[cursor])) {
            cursor += 1;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t width = cursor - start;
        if (width >= MAX_TOKEN) {
            width = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], line + start, width);
        tokens[count][width] = '\0';
        count += 1;
    }
    return count;
}

bool is_int_token(const char *tok) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t cursor = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        cursor = 1;
        if (tok[1] == '\0') {
            return false;
        }
    }
    while (tok[cursor] != '\0') {
        char ch = tok[cursor];
        if (ch < '0' || ch > '9') {
            return false;
        }
        cursor += 1;
    }
    return true;
}

bool parse_integer(const char *tok, long long *out) {
    if (!is_int_token(tok)) {
        return false;
    }
    size_t cursor = (tok[0] == '+' || tok[0] == '-') ? 1 : 0;
    long long sign = (tok[0] == '-') ? -1 : 1;
    long long acc = 0;
    while (tok[cursor] != '\0') {
        acc = acc * 10 + (tok[cursor] - '0');
        if (acc > 1000000000000LL) {
            acc = 1000000000000LL;
        }
        cursor += 1;
    }
    *out = sign * acc;
    return true;
}

bool parse_range(const char *tok, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_integer(tok, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_id(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t length = strlen(tok);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t idx = 0; idx < length; idx += 1) {
        char ch = tok[idx];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parse_filter(const char *tok) {
    return strcmp(tok, "bw") == 0 || strcmp(tok, "sepia") == 0 || strcmp(tok, "vintage") == 0 ||
           strcmp(tok, "invert") == 0 || strcmp(tok, "artistic") == 0;
}

bool arity(int count, int wanted) {
    return count == wanted;
}
