#include "app.h"

void upper_copy(char *dst, const char *src, int cap) {
    int index = 0;
    while (src[index] != '\0' && index < cap - 1) {
        char ch = src[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[index] = ch;
        index += 1;
    }
    dst[index] = '\0';
}

void tokenize_line(const char *line, TokenList *out) {
    out->count = 0;
    int index = 0;
    while (line[index] != '\0' && out->count < MAX_TOKENS) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            index += 1;
            continue;
        }
        int length = 0;
        while (line[index] != '\0' && length < TOKEN_CAP - 1) {
            char next = line[index];
            if (next == ' ' || next == '\t' || next == '\r' || next == '\n' || next == '\v' || next == '\f') {
                break;
            }
            out->items[out->count][length] = next;
            length += 1;
            index += 1;
        }
        out->items[out->count][length] = '\0';
        out->count += 1;
        while (line[index] != '\0' && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n' && line[index] != '\v' &&
               line[index] != '\f') {
            index += 1;
        }
    }
}

bool parse_int(const char *text, long long *out) {
    int length = (int)strlen(text);
    if (length == 0) {
        return false;
    }
    int start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (start >= length) {
        return false;
    }
    int digits = 0;
    int index = start;
    while (index < length) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        digits += 1;
        index += 1;
    }
    if (digits > MAX_INT_DIGITS) {
        return false;
    }
    long long magnitude = 0;
    index = start;
    while (index < length) {
        magnitude = magnitude * 10 + (long long)(text[index] - '0');
        index += 1;
    }
    *out = text[0] == '-' ? -magnitude : magnitude;
    return true;
}

bool parse_bounded(const char *text, int low, int high, int *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < (long long)low || value > (long long)high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool valid_name(const char *text) {
    int length = (int)strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    int index = 0;
    while (index < length) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool same_name(const char *left, const char *right) {
    char first[NAME_CAP];
    char second[NAME_CAP];
    upper_copy(first, left, NAME_CAP);
    upper_copy(second, right, NAME_CAP);
    return strcmp(first, second) == 0;
}
