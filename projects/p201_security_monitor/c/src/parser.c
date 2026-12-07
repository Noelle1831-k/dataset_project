#include "app.h"

#include <stdarg.h>

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    if (ch == '\f' || ch == '\v') {
        return true;
    }
    return false;
}

int tokenize(char *line, Tokens *tokens) {
    tokens->count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        char *start = cursor;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        int index = tokens->count;
        if (index < MAX_TOKENS) {
            tokens->items[index] = start;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        tokens->count += 1;
    }
    return tokens->count;
}

bool is_name(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > NAME_MAX_LEN) {
        return false;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        bool ok = false;
        if (ch >= 'a' && ch <= 'z') {
            ok = true;
        } else if (ch >= 'A' && ch <= 'Z') {
            ok = true;
        } else if (ch >= '0' && ch <= '9') {
            ok = true;
        } else if (ch == '_' || ch == '.' || ch == '-') {
            ok = true;
        }
        if (!ok) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_strict_int(const char *text, long long *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor += 1;
    }
    if (*cursor == '\0') {
        return false;
    }
    long long parsed = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        parsed = parsed * 10 + (*cursor - '0');
        if (parsed > MAX_ID) {
            return false;
        }
        cursor += 1;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool parse_bounded(const Tokens *tokens, int index, long long low, long long high, long long *value) {
    if (index >= tokens->count || index >= MAX_TOKENS) {
        return false;
    }
    long long parsed = 0;
    if (!parse_strict_int(tokens->items[index], &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

void classify_error(const Tokens *tokens, int index, long long low, long long high, char *out, size_t out_size) {
    out[0] = '\0';
    if (index >= tokens->count || index >= MAX_TOKENS) {
        snprintf(out, out_size, "ERR ARGS");
        return;
    }
    long long parsed = 0;
    if (!parse_strict_int(tokens->items[index], &parsed)) {
        snprintf(out, out_size, "ERR NUM");
        return;
    }
    if (parsed < low || parsed > high) {
        snprintf(out, out_size, "ERR RANGE");
    }
}

void buf_init(Buffer *buf) {
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

void buf_free(Buffer *buf) {
    free(buf->data);
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

static bool buf_reserve(Buffer *buf, size_t extra) {
    size_t need = buf->len + extra + 1;
    if (need <= buf->cap) {
        return true;
    }
    size_t cap = buf->cap == 0 ? 256 : buf->cap;
    while (cap < need) {
        cap *= 2;
    }
    char *grown = realloc(buf->data, cap);
    if (grown == NULL) {
        return false;
    }
    buf->data = grown;
    buf->cap = cap;
    return true;
}

void buf_line(Buffer *buf, const char *format, ...) {
    char temp[1024];
    va_list args;
    va_start(args, format);
    vsnprintf(temp, sizeof(temp), format, args);
    va_end(args);
    size_t length = strlen(temp);
    if (!buf_reserve(buf, length + 1)) {
        return;
    }
    memcpy(buf->data + buf->len, temp, length);
    buf->len += length;
    buf->data[buf->len] = '\n';
    buf->len += 1;
    buf->data[buf->len] = '\0';
}
