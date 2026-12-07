#include "app.h"

static const char *NAME_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_./:-";

int split_tokens(const char *line, char tokens[MAX_TOKENS][TOKEN_MAX]) {
    int count = 0;
    int length = 0;
    bool active = false;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (active) {
                if (count < MAX_TOKENS) {
                    tokens[count][length < TOKEN_MAX ? length : TOKEN_MAX - 1] = '\0';
                }
                count += 1;
                length = 0;
                active = false;
            }
        } else {
            if (count < MAX_TOKENS && length < TOKEN_MAX - 1) {
                tokens[count][length] = ch;
            }
            length += 1;
            active = true;
        }
        i += 1;
    }
    if (active) {
        if (count < MAX_TOKENS) {
            tokens[count][length < TOKEN_MAX ? length : TOKEN_MAX - 1] = '\0';
        }
        count += 1;
    }
    return count;
}

int is_int_token(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 10) {
        return 0;
    }
    for (size_t i = 0; i < length; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
    }
    return 1;
}

long long to_int(const char *text) {
    long long value = 0;
    size_t i = 0;
    while (text[i] != '\0') {
        value = value * 10 + (text[i] - '0');
        if (value > 1000000000LL) {
            return -1;
        }
        i += 1;
    }
    return value;
}

int valid_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 64) {
        return 0;
    }
    for (size_t i = 0; i < length; ++i) {
        if (strchr(NAME_CHARS, text[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int expect_args(int argc, int low, int high) {
    return argc >= low && argc <= high;
}

long long parse_positive(const char *text) {
    if (!is_int_token(text)) {
        return -1;
    }
    long long value = to_int(text);
    if (value <= 0) {
        return -1;
    }
    return value;
}

long long parse_bounded(const char *text, long long low, long long high) {
    if (!is_int_token(text)) {
        return -1;
    }
    long long value = to_int(text);
    if (value < low || value > high) {
        return -1;
    }
    return value;
}

int parse_module(char tokens[MAX_TOKENS][TOKEN_MAX], int argc, int index, char *out) {
    if (argc <= index) {
        strcpy(out, "*");
        return 1;
    }
    const char *token = tokens[index];
    if (strcmp(token, "*") == 0) {
        strcpy(out, "*");
        return 1;
    }
    if (!valid_name(token)) {
        return 0;
    }
    strcpy(out, token);
    return 1;
}
