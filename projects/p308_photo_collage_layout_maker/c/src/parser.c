#include "app.h"

static int is_ascii_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static int is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int parse_line(const char *line, Tokens *out) {
    int i = 0;
    int count = 0;
    out->n = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int start = i;
        while (line[i] != '\0' && !is_space(line[i])) {
            i += 1;
        }
        int len = i - start;
        if (len >= TOKEN_MAX) {
            len = TOKEN_MAX - 1;
        }
        if (count >= MAX_TOKENS) {
            break;
        }
        int k = 0;
        while (k < len) {
            out->tok[count][k] = line[start + k];
            k += 1;
        }
        out->tok[count][len] = '\0';
        count += 1;
    }
    out->n = count;
    return count;
}

int valid_id(const char *text) {
    int len = (int)strlen(text);
    if (len < 1 || len > ID_MAX) {
        return 0;
    }
    if (!is_ascii_letter(text[0])) {
        return 0;
    }
    int i = 1;
    while (i < len) {
        char ch = text[i];
        if (!(is_ascii_letter(ch) || is_ascii_digit(ch) || ch == '_')) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int to_int(const char *text, int *out) {
    int len = (int)strlen(text);
    if (len < 1 || len > INT_MAX_LEN) {
        return 0;
    }
    int start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (start == len) {
        return 0;
    }
    int i = start;
    while (i < len) {
        if (!is_ascii_digit(text[i])) {
            return 0;
        }
        i += 1;
    }
    *out = atoi(text);
    return 1;
}

int in_range(int value, int lo, int hi) {
    return value >= lo && value <= hi;
}

void upper_command(const char *token, char *out) {
    int i = 0;
    while (token[i] != '\0' && i < TOKEN_MAX - 1) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
}
