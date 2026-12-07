#include "app.h"

#include <ctype.h>

/* Buffer assembly plus token and scalar validation helpers. */

void buf_reset(Buffer *buf) {
    buf->len = 0;
    buf->text[0] = '\0';
}

void buf_add(Buffer *buf, const char *text) {
    size_t len = strlen(text);
    if (buf->len + len >= OUT_CAP) {
        len = OUT_CAP - 1 - buf->len;
    }
    memcpy(buf->text + buf->len, text, len);
    buf->len += len;
    buf->text[buf->len] = '\0';
}

void buf_addf(Buffer *buf, const char *fmt, ...) {
    char tmp[256];
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(tmp, sizeof(tmp), fmt, ap);
    va_end(ap);
    buf_add(buf, tmp);
}

void tokenize(const char *line, Tokens *tokens) {
    int i = 0;
    tokens->count = 0;
    while (line[i] != '\0' && tokens->count < MAX_TOKENS) {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int len = 0;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            if (len < TOKEN_LEN - 1) {
                tokens->items[tokens->count][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        tokens->items[tokens->count][len] = '\0';
        tokens->count += 1;
    }
}

bool parse_int(const char *text, int low, int high, int *out) {
    size_t n = strlen(text);
    if (n == 0 || n > 9) {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (pos >= n) {
        return false;
    }
    int value = 0;
    while (pos < n) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        pos += 1;
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *text, size_t limit, char *out, size_t cap) {
    size_t n = strlen(text);
    if (n == 0 || n > limit || n >= cap) {
        return false;
    }
    for (size_t i = 0; i < n; i += 1) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_')) {
            return false;
        }
    }
    memcpy(out, text, n + 1);
    return true;
}

bool parse_track(const char *text) {
    const char *names[4] = {"city", "desert", "alpine", "coast"};
    for (int i = 0; i < 4; i += 1) {
        if (strcmp(text, names[i]) == 0) {
            return true;
        }
    }
    return false;
}

bool parse_vehicle(const char *text) {
    const char *names[4] = {"bolt", "comet", "titan", "viper"};
    for (int i = 0; i < 4; i += 1) {
        if (strcmp(text, names[i]) == 0) {
            return true;
        }
    }
    return false;
}
