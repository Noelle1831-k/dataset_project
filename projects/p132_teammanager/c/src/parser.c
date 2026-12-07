#include "app.h"

#include <stdarg.h>

int tokenize(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    size_t begin = 0;
    size_t end = strlen(line);
    size_t i;
    size_t len;
    int count = 0;
    const char *blanks = " \t\r\n";
    while (begin < end && strchr(blanks, line[begin]) != NULL) {
        begin += 1;
    }
    while (end > begin && strchr(blanks, line[end - 1]) != NULL) {
        end -= 1;
    }
    i = begin;
    while (i < end) {
        while (i < end && (line[i] == ' ' || line[i] == '\t')) {
            i += 1;
        }
        if (i >= end) {
            break;
        }
        len = 0;
        while (i < end && line[i] != ' ' && line[i] != '\t') {
            if (len < TOKEN_LEN - 1) {
                tokens[count][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        if (count < max_tokens) {
            tokens[count][len] = '\0';
            count += 1;
        }
    }
    return count;
}

int parse_int_arg(const char *text, int low, int high, int *out) {
    const char *body = text;
    size_t len;
    size_t i;
    int sign = 1;
    long long value = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (body[0] == '-' || body[0] == '+') {
        if (body[0] == '-') {
            sign = -1;
        }
        body += 1;
    }
    len = strlen(body);
    if (len == 0 || len > 12) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        if (body[i] < '0' || body[i] > '9') {
            return 0;
        }
    }
    for (i = 0; i < len; i += 1) {
        value = value * 10 + (long long)(body[i] - '0');
    }
    value *= sign;
    if (value < (long long)low || value > (long long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_role(const char *text, char *out) {
    static const char *roles[4] = {"gk", "def", "mid", "fwd"};
    int i;
    for (i = 0; i < 4; i += 1) {
        if (strcmp(text, roles[i]) == 0) {
            strncpy(out, roles[i], 4);
            out[3] = '\0';
            return 1;
        }
    }
    return 0;
}

int valid_id(const char *text) {
    size_t len = strlen(text);
    size_t i;
    if (len == 0 || len > MAX_ID) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int arity(int count, int want) {
    return count == want;
}

void out_reset(Out *out) {
    out->count = 0;
}

void out_push(Out *out, const char *text) {
    if (out->count >= OUT_LINES) {
        return;
    }
    snprintf(out->lines[out->count], OUT_LEN, "%s", text);
    out->count += 1;
}

void out_pushf(Out *out, const char *fmt, ...) {
    va_list args;
    if (out->count >= OUT_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], OUT_LEN, fmt, args);
    va_end(args);
    out->count += 1;
}
