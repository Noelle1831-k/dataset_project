#include "app.h"

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static char upper_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return (char)(ch - 32);
    }
    return ch;
}

int parse_line(const char *line, ParsedLine *out) {
    int len = 0;
    int begin = 0;
    int end = 0;
    int idx = 0;
    int argc = 0;
    out->argc = 0;
    out->cmd[0] = '\0';
    if (line == NULL) {
        return 0;
    }
    while (line[len] != '\0') {
        len += 1;
    }
    while (begin < len) {
        char ch = line[begin];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            begin += 1;
        } else {
            break;
        }
    }
    if (begin >= len) {
        return 0;
    }
    end = len;
    while (end > begin) {
        char ch = line[end - 1];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            end -= 1;
        } else {
            break;
        }
    }
    idx = begin;
    while (idx < end) {
        int start = idx;
        int tok_len = 0;
        int copy_len = 0;
        char *dest = NULL;
        while (idx < end) {
            char ch = line[idx];
            if (ch == ' ' || ch == '\t') {
                break;
            }
            idx += 1;
        }
        tok_len = idx - start;
        if (argc == 0) {
            copy_len = tok_len < 15 ? tok_len : 15;
            for (int i = 0; i < copy_len; i += 1) {
                out->cmd[i] = upper_char(line[start + i]);
            }
            out->cmd[copy_len] = '\0';
        } else if (argc - 1 < ARG_MAX) {
            copy_len = tok_len < TOKEN_MAX - 1 ? tok_len : TOKEN_MAX - 1;
            dest = out->args[argc - 1];
            for (int i = 0; i < copy_len; i += 1) {
                dest[i] = line[start + i];
            }
            dest[copy_len] = '\0';
        }
        argc += 1;
        while (idx < end) {
            char ch = line[idx];
            if (ch == ' ' || ch == '\t') {
                idx += 1;
            } else {
                break;
            }
        }
    }
    out->argc = argc - 1;
    return argc > 0 ? 1 : 0;
}

int is_int(const char *text) {
    int start = 0;
    int i = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    for (i = start; text[i] != '\0'; i += 1) {
        if (!is_digit_char(text[i])) {
            return 0;
        }
    }
    return 1;
}

int to_int(const char *text, int *ok) {
    long long value = 0;
    int sign = 1;
    int start = 0;
    int i = 0;
    *ok = 0;
    if (!is_int(text)) {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    for (i = start; text[i] != '\0'; i += 1) {
        value = value * 10 + (text[i] - '0');
        if (value > 2000000000LL) {
            return 0;
        }
    }
    *ok = 1;
    return (int)value * sign;
}

int parse_positive(const char *text, int *ok) {
    int value = to_int(text, ok);
    if (!*ok || value <= 0) {
        *ok = 0;
        return 0;
    }
    return value;
}

int parse_nonneg(const char *text, int *ok) {
    int value = to_int(text, ok);
    if (!*ok || value < 0) {
        *ok = 0;
        return 0;
    }
    return value;
}

int parse_rotation(const char *text, int *ok) {
    int value = to_int(text, ok);
    int norm = 0;
    if (!*ok) {
        return 0;
    }
    norm = value % 360;
    if (norm < 0) {
        norm += 360;
    }
    if (norm == 0 || norm == 90 || norm == 180 || norm == 270) {
        return norm;
    }
    *ok = 0;
    return 0;
}

int parse_delta(const char *text, int *ok) {
    int value = to_int(text, ok);
    if (!*ok) {
        return 0;
    }
    if (value == -270 || value == -180 || value == -90) {
        return value;
    }
    if (value == 90 || value == 180 || value == 270) {
        return value;
    }
    *ok = 0;
    return 0;
}

int expect_count(int argc, int count) {
    return argc == count;
}
