#include "app.h"

int split_tokens(const char *line, char tokens[][MAX_TOKEN]) {
    int count = 0;
    int len = 0;
    char buf[MAX_TOKEN];
    for (int i = 0; line[i] != '\0'; i++) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (len > 0) {
                buf[len] = '\0';
                if (count < MAX_TOKENS) {
                    strcpy(tokens[count], buf);
                    count++;
                }
                len = 0;
            }
        } else {
            if (len < MAX_TOKEN - 1) {
                buf[len] = ch;
                len++;
            }
        }
    }
    if (len > 0 && count < MAX_TOKENS) {
        buf[len] = '\0';
        strcpy(tokens[count], buf);
        count++;
    }
    return count;
}

void upper_word(const char *text, char *out) {
    int i = 0;
    for (; text[i] != '\0'; i++) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 32);
        } else {
            out[i] = ch;
        }
    }
    out[i] = '\0';
}

int is_digits(const char *text) {
    if (text[0] == '\0') {
        return 0;
    }
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int parse_int_strict(const char *text, int lo, int hi, int *out) {
    if (!is_digits(text)) {
        return 0;
    }
    long long value = 0;
    for (int i = 0; text[i] != '\0'; i++) {
        value = value * 10 + (text[i] - '0');
        if (value > hi) {
            return 0;
        }
    }
    if (value < lo) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_name(const char *text) {
    int len = (int)strlen(text);
    if (len == 0 || len > MAX_NAME) {
        return 0;
    }
    for (int i = 0; i < len; i++) {
        char ch = text[i];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}
