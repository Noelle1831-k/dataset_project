#include "app.h"

bool is_ascii_alnum(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch >= 'a' && ch <= 'z';
}

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t start = i;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        size_t len = i - start;
        if (len > TOKEN_MAX - 1) {
            len = TOKEN_MAX - 1;
        }
        memcpy(tokens[count], line + start, len);
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *text, long long *out) {
    *out = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    long long value = 0;
    size_t i = start;
    while (text[i] != '\0') {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000000000000LL) {
            return false;
        }
        i += 1;
    }
    *out = sign * value;
    return true;
}

bool parse_range(const char *text, int low, int high, int *out) {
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

bool valid_token(const char *text, int limit) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t len = strlen(text);
    if ((int)len > limit) {
        return false;
    }
    size_t i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        if (is_ascii_alnum(ch) || ch == '_') {
            i += 1;
            continue;
        }
        return false;
    }
    return true;
}

bool parse_track(const char *text, char *out) {
    if (!valid_token(text, TRACK_LIMIT)) {
        return false;
    }
    size_t i = 0;
    while (text[i] != '\0' && i < TRACK_LIMIT) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            out[i] = (char)(ch - 'a' + 'A');
        } else {
            out[i] = ch;
        }
        i += 1;
    }
    out[i] = '\0';
    return true;
}
