#include "app.h"

int tokenize(char *line, char **tokens) {
    int count = 0;
    int pos = 0;
    int length = (int)strlen(line);
    while (pos < length) {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            line[pos] = '\0';
            pos += 1;
            continue;
        }
        if (count >= TOKEN_CAP) {
            break;
        }
        tokens[count] = line + pos;
        count += 1;
        while (pos < length) {
            ch = line[pos];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            pos += 1;
        }
        if (pos < length) {
            line[pos] = '\0';
            pos += 1;
        }
    }
    return count;
}

void normalize_command(char *text) {
    int pos = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch >= 'a' && ch <= 'z') {
            text[pos] = (char)(ch - 'a' + 'A');
        }
        pos += 1;
    }
}

int is_name(const char *text) {
    int length = (int)strlen(text);
    if (length == 0 || length > NAME_LIMIT) {
        return 0;
    }
    char first = text[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z') ||
          first == '_')) {
        return 0;
    }
    int pos = 0;
    while (pos < length) {
        char ch = text[pos];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
        pos += 1;
    }
    return 1;
}

int scan_integer(const char *text, long long limit, long long *out) {
    int length = (int)strlen(text);
    if (length == 0 || length > 8) {
        return 0;
    }
    int pos = 0;
    bool negative = false;
    if (text[0] == '-' || text[0] == '+') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (pos == length) {
        return 0;
    }
    long long value = 0;
    while (pos < length) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > limit) {
            return 0;
        }
        pos += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int parse_index(const char *text, int *out) {
    long long value = 0;
    if (!scan_integer(text, IDX_LIMIT - 1, &value)) {
        return 0;
    }
    if (value < 0) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_value(const char *text, int *out) {
    long long value = 0;
    if (!scan_integer(text, VAL_LIMIT, &value)) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_positive(const char *text, int maximum, int *out) {
    long long value = 0;
    if (!scan_integer(text, maximum, &value)) {
        return 0;
    }
    if (value <= 0) {
        return 0;
    }
    *out = (int)value;
    return 1;
}
