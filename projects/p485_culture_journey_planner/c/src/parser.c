#include "app.h"

static const char *ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
static const char *COUNTRY_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ_-";

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

void copy_text(char *dst, size_t cap, const char *src) {
    size_t len;
    if (cap == 0) {
        return;
    }
    len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

Tokens tokenize(const char *line) {
    Tokens out;
    size_t i = 0;
    out.count = 0;
    while (line[i] != '\0') {
        size_t len = 0;
        char scratch[TOKEN_MAX];
        while (line[i] != '\0' && is_space(line[i])) {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        while (line[i] != '\0' && !is_space(line[i])) {
            if (len < TOKEN_MAX - 1) {
                scratch[len] = line[i];
                len++;
            }
            i++;
        }
        scratch[len] = '\0';
        if (out.count < TOKEN_COUNT) {
            copy_text(out.tokens[out.count], TOKEN_MAX, scratch);
            out.count++;
        }
    }
    return out;
}

bool parse_int(const char *text, int low, int high, int *out) {
    size_t i = 0;
    size_t len = strlen(text);
    long long value = 0;
    if (len == 0 || len > 12) {
        return false;
    }
    if (text[0] == '+') {
        i = 1;
    }
    if (i >= len) {
        return false;
    }
    while (i < len) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
        i++;
    }
    if (value < low) {
        return false;
    }
    *out = (int)value;
    return true;
}

static bool allowed_chars(const char *text, const char *allowed) {
    size_t i;
    for (i = 0; text[i] != '\0'; i++) {
        if (strchr(allowed, text[i]) == NULL) {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *text) {
    size_t len = strlen(text);
    if (len < 1 || len > 16) {
        return false;
    }
    return allowed_chars(text, ID_CHARS);
}

bool valid_country(const char *text) {
    size_t len = strlen(text);
    if (len < 1 || len > 12) {
        return false;
    }
    return allowed_chars(text, COUNTRY_CHARS);
}

bool valid_kind(const char *text) {
    return strcmp(text, "landmark") == 0 || strcmp(text, "museum") == 0 ||
           strcmp(text, "festival") == 0 || strcmp(text, "event") == 0;
}

void buf_init(Buffer *buffer) {
    buffer->len = 0;
    buffer->data[0] = '\0';
}

void buf_add(Buffer *buffer, const char *text) {
    size_t len = strlen(text);
    if (buffer->len + len >= OUT_MAX) {
        len = OUT_MAX - 1 - buffer->len;
    }
    memcpy(buffer->data + buffer->len, text, len);
    buffer->len += len;
    buffer->data[buffer->len] = '\0';
}

void buf_add_int(Buffer *buffer, int value) {
    char tmp[32];
    snprintf(tmp, sizeof(tmp), "%d", value);
    buf_add(buffer, tmp);
}
