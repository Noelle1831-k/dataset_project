#include "app.h"

int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, char *buf, size_t buflen, char **toks, int max_tok) {
    size_t length = strlen(line);
    size_t index = 0;
    int count = 0;
    if (length >= buflen) {
        return -1;
    }
    memcpy(buf, line, length + 1);
    while (index < length) {
        while (index < length && is_space_char(buf[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        if (count >= max_tok) {
            return -1;
        }
        size_t start = index;
        while (index < length && !is_space_char(buf[index])) {
            index += 1;
        }
        if (index - start >= TOKEN_LEN) {
            return -1;
        }
        if (index < length) {
            buf[index] = '\0';
            index += 1;
        }
        toks[count] = buf + start;
        count += 1;
    }
    return count;
}

int is_ident(const char *text) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length < 1 || length > MAX_ID_LEN) {
        return 0;
    }
    while (index < length) {
        char ch = text[index];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int is_word(const char *text, size_t limit) {
    size_t length = strlen(text);
    size_t index = 0;
    if (length < 1 || length > limit) {
        return 0;
    }
    while (index < length) {
        int code = (int)(unsigned char)text[index];
        if (code < 33 || code > 126) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parse_int_strict(const char *text, int *out) {
    size_t length = strlen(text);
    size_t index = 0;
    int sign = 1;
    long long value = 0;
    if (length < 1) {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= length) {
        return 0;
    }
    while (index < length) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > MAX_INT_MAGNITUDE) {
            return 0;
        }
        index += 1;
    }
    *out = (int)(sign * value);
    return 1;
}

int field_id(const char *token) {
    if (strcmp(token, "name") == 0) {
        return F_NAME;
    }
    if (strcmp(token, "minp") == 0) {
        return F_MINP;
    }
    if (strcmp(token, "maxp") == 0) {
        return F_MAXP;
    }
    if (strcmp(token, "dur") == 0) {
        return F_DUR;
    }
    if (strcmp(token, "cx") == 0) {
        return F_CX;
    }
    if (strcmp(token, "rating") == 0) {
        return F_RATING;
    }
    if (strcmp(token, "theme") == 0) {
        return F_THEME;
    }
    return 0;
}

int abs_int(int value) {
    if (value < 0) {
        return -value;
    }
    return value;
}
