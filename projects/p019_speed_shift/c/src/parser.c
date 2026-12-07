#include "app.h"

void out_reset(Output *out) {
    out->count = 0;
}

void out_add(Output *out, const char *line) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    size_t len = strlen(line);
    if (len >= MAX_LINE_LEN) {
        len = MAX_LINE_LEN - 1;
    }
    memcpy(out->lines[out->count], line, len);
    out->lines[out->count][len] = '\0';
    out->count += 1;
}

int cli_split(char *line, char **tokens, int max) {
    int count = 0;
    char *token = strtok(line, " \t\r\n\v\f");
    while (token != NULL && count < max) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return count;
}

bool cli_valid_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t len = strlen(token);
    if (len < 1 || len > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_') {
            continue;
        }
        return false;
    }
    return true;
}

bool cli_parse_int(const char *token, long long low, long long high, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t i = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        i = 1;
    }
    if (token[i] == '\0') {
        return false;
    }
    long long value = 0;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 100000000000LL) {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

int cli_parse_gears(char **tokens, int count, long long *gears) {
    if (count < 1 || count > MAX_GEARS) {
        return 0;
    }
    for (int i = 0; i < count; i += 1) {
        if (!cli_parse_int(tokens[i], 1, 6, &gears[i])) {
            return 0;
        }
    }
    return count;
}
