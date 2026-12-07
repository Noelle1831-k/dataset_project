#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

void copy_text(char *dest, size_t cap, const char *source) {
    size_t idx = 0;
    if (cap == 0) {
        return;
    }
    while (idx + 1 < cap && source[idx] != '\0') {
        dest[idx] = source[idx];
        idx += 1;
    }
    dest[idx] = '\0';
}

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
            count += 1;
        }
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool is_word(const char *text, int max_len) {
    int length = (int)strlen(text);
    if (length < 1 || length > max_len) {
        return false;
    }
    char first = text[0];
    bool lead_letter = (first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z');
    if (!lead_letter) {
        return false;
    }
    for (int idx = 1; idx < length; idx += 1) {
        char ch = text[idx];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        bool mark = ch == '_' || ch == '-';
        if (!letter && !digit && !mark) {
            return false;
        }
    }
    return true;
}

bool parse_integer(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t idx = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        idx = 1;
    }
    if (text[idx] == '\0') {
        return false;
    }
    long long acc = 0;
    while (text[idx] != '\0') {
        char ch = text[idx];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
        if (acc > 1000000000000LL) {
            return false;
        }
        idx += 1;
    }
    *value = sign * acc;
    return true;
}

bool parse_id(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_integer(text, &parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > 1000000000LL) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

void command_of(const char *token, char *out, size_t cap) {
    size_t idx = 0;
    if (cap == 0) {
        return;
    }
    while (token[idx] != '\0' && idx + 1 < cap) {
        char ch = token[idx];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[idx] = ch;
        idx += 1;
    }
    out[idx] = '\0';
}
