#include "app.h"

int tokenize_line(const char *line, char tokens[][TOKEN_MAX]) {
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r' || line[pos] == '\n') {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (line[pos] != '\0' && line[pos] != ' ' && line[pos] != '\t' && line[pos] != '\r' && line[pos] != '\n') {
            pos += 1;
        }
        if (count < MAX_TOKENS) {
            size_t len = pos - start;
            if (len >= (size_t)TOKEN_MAX) {
                len = (size_t)TOKEN_MAX - 1;
            }
            memcpy(tokens[count], line + start, len);
            tokens[count][len] = '\0';
            count += 1;
        }
    }
    return count;
}

bool token_is_digits(const char *text) {
    if (text[0] == '\0') {
        return false;
    }
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

bool parse_uint(const char *text, long long *out) {
    if (!token_is_digits(text)) {
        return false;
    }
    if (strlen(text) > 10) {
        return false;
    }
    long long value = 0;
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        value = value * 10 + (long long)(text[i] - '0');
        if (value > MAX_VALUE) {
            return false;
        }
    }
    *out = value;
    return true;
}

int parse_mode(const char *text) {
    for (int code = 0; code < MODE_COUNT; code += 1) {
        if (strcmp(text, mode_name(code)) == 0) {
            return code;
        }
    }
    return -1;
}

const char *mode_name(int code) {
    static const char *names[MODE_COUNT] = {"WALK", "BIKE", "BUS", "RAIL"};
    if (code < 0 || code >= MODE_COUNT) {
        return "?";
    }
    return names[code];
}

bool valid_stop(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > (size_t)MAX_STOP_LEN) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}
