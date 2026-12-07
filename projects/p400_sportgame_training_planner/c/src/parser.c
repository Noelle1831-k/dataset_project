#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n\v\f");
    while (token != NULL) {
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return count;
}

bool parse_int(const char *token, int *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int pos = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (token[0] == '+') {
        pos = 1;
    }
    if (token[pos] == '\0') {
        return false;
    }
    long long value = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    *out = (int)(sign * value);
    return true;
}

bool parse_bounded(const char *token, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *token, int *out) {
    return parse_bounded(token, 1, 1000000, out);
}

bool parse_name(const char *token, int limit, char *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int length = (int)strlen(token);
    if (length > limit) {
        return false;
    }
    int index = 0;
    while (index < length) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = (ch >= '0' && ch <= '9');
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
        index += 1;
    }
    snprintf(out, (size_t)(limit + 1), "%s", token);
    return true;
}

void upper_copy(char *dst, const char *src) {
    int pos = 0;
    while (src[pos] != '\0') {
        char ch = src[pos];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[pos] = ch;
        pos += 1;
    }
    dst[pos] = '\0';
}

void print_err(const char *message) {
    printf("%s\n", message);
}
