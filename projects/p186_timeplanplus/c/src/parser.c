#include "app.h"

static int is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

void split_line(const char *line, TokenList *out) {
    const int length = (int)strlen(line);
    int index = 0;
    out->count = 0;
    while (index < length) {
        while (index < length && is_space(line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        const int start = index;
        while (index < length && !is_space(line[index])) {
            index += 1;
        }
        int span = index - start;
        if (out->count < MAX_TOKENS) {
            if (span >= LINE_LEN) {
                span = LINE_LEN - 1;
            }
            memcpy(out->tokens[out->count], line + start, (size_t)span);
            out->tokens[out->count][span] = '\0';
            out->count += 1;
        } else {
            out->count = MAX_TOKENS + 1;
        }
    }
}

int parse_integer(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int index = 0;
    int negative = 0;
    if (text[0] == '-') {
        negative = 1;
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    long long acc = 0;
    while (text[index] != '\0') {
        const char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (long long)(ch - '0');
        if (acc > 1000000000LL) {
            return 0;
        }
        index += 1;
    }
    if (negative) {
        *value = (int)(-acc);
    } else {
        *value = (int)acc;
    }
    return 1;
}

const char *check_bounded(const char *text, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_integer(text, &parsed)) {
        return "BAD_INT";
    }
    if (parsed < low || parsed > high) {
        return "BAD_RANGE";
    }
    *value = parsed;
    return NULL;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    const int length = (int)strlen(text);
    if (length == 0 || length > 16) {
        return 0;
    }
    for (int index = 0; index < length; index += 1) {
        const char ch = text[index];
        const int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        const int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

const char *check_id(const char *text, char *out) {
    if (!valid_id(text)) {
        return "BAD_ID";
    }
    memcpy(out, text, strlen(text) + 1);
    return NULL;
}
