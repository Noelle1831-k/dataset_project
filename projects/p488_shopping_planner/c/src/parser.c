#include "app.h"

int split_ws(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    char current[TOKEN_MAX];
    int len = 0;
    int count = 0;
    int pos = 0;
    while (1) {
        char ch = line[pos];
        int is_sep = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\0');
        if (is_sep) {
            if (len > 0) {
                current[len] = '\0';
                if (count < max_tokens) {
                    strcpy(tokens[count], current);
                }
                count += 1;
                len = 0;
            }
            if (ch == '\0') {
                break;
            }
        } else if (len < TOKEN_MAX - 1) {
            current[len] = ch;
            len += 1;
        }
        pos += 1;
    }
    if (count > max_tokens) {
        return max_tokens + 1;
    }
    return count;
}

ParseResult parse_int(const char *token, int low, int high) {
    ParseResult result;
    int pos = 0;
    long long value = 0;
    result.status = 1;
    result.value = 0;
    if (token == NULL || token[0] == '\0') {
        return result;
    }
    for (pos = 0; token[pos] != '\0'; ++pos) {
        if (token[pos] < '0' || token[pos] > '9') {
            return result;
        }
    }
    for (pos = 0; token[pos] != '\0'; ++pos) {
        value = value * 10 + (token[pos] - '0');
        if (value > INT_CAP) {
            result.status = 2;
            return result;
        }
    }
    if (value < low || value > high) {
        result.status = 2;
        return result;
    }
    result.status = 0;
    result.value = (int)value;
    return result;
}

int valid_word(const char *token, int max_len) {
    int len = 0;
    int pos = 0;
    if (token == NULL) {
        return 0;
    }
    len = (int)strlen(token);
    if (len == 0 || len > max_len) {
        return 0;
    }
    for (pos = 0; pos < len; ++pos) {
        char ch = token[pos];
        int digit = (ch >= '0' && ch <= '9');
        int upper = (ch >= 'A' && ch <= 'Z');
        int lower = (ch >= 'a' && ch <= 'z');
        if (digit || upper || lower || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int require_int(const char *token, int low, int high, int *ok) {
    ParseResult parsed = parse_int(token, low, high);
    *ok = 0;
    if (parsed.status == 1) {
        printf("ERR ARG\n");
        return 0;
    }
    if (parsed.status == 2) {
        printf("ERR RANGE\n");
        return 0;
    }
    *ok = 1;
    return parsed.value;
}

int require_capacity(const char *token, int *ok) {
    return require_int(token, 1, 1000, ok);
}

int require_zone(const char *token, int *ok) {
    return require_int(token, 0, 999, ok);
}

int require_priority(const char *token, int *ok) {
    return require_int(token, 0, 9, ok);
}
