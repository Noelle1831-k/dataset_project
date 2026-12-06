#include "../src/app.h"

static int is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r') {
        return 1;
    }
    return ch == '\n' || ch == '\f' || ch == '\v';
}

static int is_alpha(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    return ch >= 'a' && ch <= 'z';
}

static int is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize(char *line, char **parts, int max_parts) {
    int count = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && is_space(line[i])) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        if (count >= max_parts) {
            break;
        }
        parts[count] = &line[i];
        count += 1;
        while (i < len && !is_space(line[i])) {
            i += 1;
        }
        if (i < len) {
            line[i] = '\0';
            i += 1;
        }
    }
    return count;
}

int parse_int(const char *text, int lo, int hi, int *out) {
    size_t start = 0;
    size_t len = strlen(text);
    int negative = 0;
    if (len == 0) {
        return 0;
    }
    if (text[0] == '+') {
        start = 1;
    } else if (text[0] == '-') {
        start = 1;
        negative = 1;
    }
    if (start >= len || len - start > 9) {
        return 0;
    }
    int value = 0;
    size_t i = start;
    while (i < len) {
        char ch = text[i];
        if (!is_digit(ch)) {
            return 0;
        }
        value = value * 10 + (ch - '0');
        i += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int parse_name(const char *text) {
    size_t len = strlen(text);
    if (len < 1 || len > MAX_NAME) {
        return 0;
    }
    size_t i = 0;
    while (i < len) {
        char ch = text[i];
        if (!is_alpha(ch) && !is_digit(ch) && ch != '_') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_flag(const char *text, int *out) {
    if (strcmp(text, "0") == 0) {
        *out = 0;
        return 1;
    }
    if (strcmp(text, "1") == 0) {
        *out = 1;
        return 1;
    }
    return 0;
}

int parse_status(const char *text, char *out) {
    size_t i = 0;
    while (text[i] != '\0' && i < 8) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
    if (strcmp(out, "RACING") == 0 || strcmp(out, "FINISHED") == 0 ||
        strcmp(out, "BUSTED") == 0 || strcmp(out, "ANY") == 0) {
        return 1;
    }
    return 0;
}
