#include "app.h"

#include <ctype.h>

bool valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    const char *p = token;
    bool negative = false;
    if (*p == '-') {
        if (p[1] == '\0') {
            return false;
        }
        negative = true;
        p += 1;
    }
    long long number = 0;
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return false;
        }
        number = number * 10 + (*p - '0');
        if (number > 1000000000LL) {
            return false;
        }
        p += 1;
    }
    *value = negative ? -number : number;
    return true;
}

bool parse_args_ints(const ParsedLine *line, int start, int count, long long *values) {
    if (line->argc != start + count) {
        return false;
    }
    for (int i = 0; i < count; i += 1) {
        if (!parse_int(line->args[start + i], &values[i])) {
            return false;
        }
    }
    return true;
}

bool parse_line(const char *line, ParsedLine *out) {
    const char *p = line;
    out->argc = 0;
    out->command[0] = '\0';
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p += 1;
    }
    if (*p == '\0' || *p == '#') {
        return false;
    }
    int ci = 0;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (ci < 31) {
            out->command[ci] = (char)toupper((unsigned char)*p);
            ci += 1;
        }
        p += 1;
    }
    out->command[ci] = '\0';
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        int ai = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (out->argc < MAX_TOKENS && ai < MAX_TOKEN - 1) {
                out->args[out->argc][ai] = *p;
                ai += 1;
            }
            p += 1;
        }
        if (out->argc < MAX_TOKENS) {
            out->args[out->argc][ai] = '\0';
            out->argc += 1;
        }
    }
    return true;
}
