#include "app.h"

int tokenize(char *line, char **tokens, int maxTokens) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
            line[i] = '\0';
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= maxTokens) {
            break;
        }
        tokens[count] = &line[i];
        count += 1;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            i += 1;
        }
    }
    return count;
}

int is_token(const char *text) {
    if (text == NULL) {
        return 0;
    }
    int len = (int)strlen(text);
    if (len == 0 || len > NAME_LIMIT) {
        return 0;
    }
    for (int i = 0; i < len; i += 1) {
        char ch = text[i];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '_') {
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_strict_int(const char *text, int lo, int hi, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    const char *body = text;
    int sign = 1;
    if (body[0] == '-' || body[0] == '+') {
        if (body[0] == '-') {
            sign = -1;
        }
        body += 1;
    }
    int len = (int)strlen(body);
    if (len == 0 || len > 12) {
        return 0;
    }
    long long digits = 0;
    for (int i = 0; i < len; i += 1) {
        char ch = body[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        digits = digits * 10 + (long long)(ch - '0');
    }
    long long value = (long long)sign * digits;
    if (value < (long long)lo || value > (long long)hi) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_positive(const char *text, int *out) {
    return parse_strict_int(text, 1, 1000000000, out);
}

int parse_filter(const char *text, int *valid) {
    char upper[16];
    if (text == NULL) {
        *valid = 0;
        return -1;
    }
    int len = (int)strlen(text);
    if (len == 0 || len >= (int)sizeof(upper)) {
        *valid = 0;
        return -1;
    }
    for (int i = 0; i < len; i += 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        upper[i] = ch;
    }
    upper[len] = '\0';
    if (strcmp(upper, "ACTIVE") == 0) {
        *valid = 1;
        return STATUS_ACTIVE;
    }
    if (strcmp(upper, "RESOLVED") == 0) {
        *valid = 1;
        return STATUS_RESOLVED;
    }
    if (strcmp(upper, "ALL") == 0) {
        *valid = 1;
        return FILTER_ALL;
    }
    *valid = 0;
    return -1;
}

int need_args(int count, int want) {
    return count == want;
}

void res_reset(Result *res) {
    res->ok = 0;
    res->count = 0;
}

void res_err(Result *res, const char *code) {
    res->ok = 0;
    res->count = 0;
    res_add(res, "ERR %s", code);
}

void res_add(Result *res, const char *fmt, ...) {
    if (res->count >= RES_MAX_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(res->lines[res->count], RES_LINE_LEN, fmt, args);
    va_end(args);
    res->count += 1;
}
