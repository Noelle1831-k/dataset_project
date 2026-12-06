#include "app.h"

void tokens_init(Tokens *tokens) {
    tokens->count = 0;
}

void tokenize_line(const char *line, Tokens *tokens) {
    int count = 0;
    int index = 0;
    size_t length = strlen(line);
    size_t pos = 0;
    while (pos <= length) {
        char ch = line[pos];
        int boundary = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\0');
        if (boundary) {
            if (index > 0 && count < MAX_TOKENS) {
                if (index >= TOKEN_LEN) {
                    index = TOKEN_LEN - 1;
                }
                tokens->items[count][index] = '\0';
                count += 1;
            }
            index = 0;
            if (ch == '\0') {
                break;
            }
            pos += 1;
            continue;
        }
        if (count < MAX_TOKENS && index < TOKEN_LEN - 1) {
            tokens->items[count][index] = ch;
            index += 1;
        }
        pos += 1;
    }
    tokens->count = count;
}

int parse_uint(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    long long value = 0;
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        value = value * 10 + (text[i] - '0');
        if (value > 1000000) {
            return 0;
        }
        i += 1;
    }
    *out = (int)value;
    return 1;
}

int parse_signed(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    const char *body = text;
    int sign = 1;
    if (body[0] == '-') {
        sign = -1;
        body += 1;
    } else if (body[0] == '+') {
        body += 1;
    }
    int magnitude = 0;
    if (!parse_uint(body, &magnitude)) {
        return 0;
    }
    *out = magnitude * sign;
    return 1;
}

int parse_id(const char *text, char *out) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        ok = ok || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return 0;
        }
        i += 1;
    }
    strcpy(out, text);
    return 1;
}

int parse_sector(const char *text, int *out) {
    int value = 0;
    if (!parse_uint(text, &value)) {
        return 0;
    }
    if (value < 2 || value > 64) {
        return 0;
    }
    *out = value;
    return 1;
}

int bounded(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_signed(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

int bounded_uint(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_uint(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = value;
    return 1;
}

void fail_text(char *out, const char *code) {
    sprintf(out, "ERR %s", code);
}

void append_text(char *out, const char *text) {
    sprintf(out + strlen(out), "%s", text);
}

void append_int(char *out, int value) {
    sprintf(out + strlen(out), "%d", value);
}

void upper_text(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
        i += 1;
    }
}

int abs_int(int value) {
    if (value < 0) {
        return -value;
    }
    return value;
}
