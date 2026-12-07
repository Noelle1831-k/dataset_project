#include "app.h"

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

bool is_alnum(char ch) {
    return is_digit(ch) || is_alpha(ch);
}

void tokens_split(const char *line, Tokens *out) {
    char current[TOKEN_LEN];
    int length = 0;
    bool started = false;
    out->count = 0;
    int index = 0;
    while (line[index] != '\0') {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (started) {
                if (out->count < MAX_TOKENS) {
                    current[length] = '\0';
                    memcpy(out->items[out->count], current, (size_t)length + 1);
                    out->count += 1;
                }
                length = 0;
                started = false;
            }
        } else {
            if (length < TOKEN_LEN - 1) {
                current[length] = ch;
                length += 1;
            }
            started = true;
        }
        index += 1;
    }
    if (started && out->count < MAX_TOKENS) {
        current[length] = '\0';
        memcpy(out->items[out->count], current, (size_t)length + 1);
        out->count += 1;
    }
}

void tokens_tail(const Tokens *in, Tokens *out) {
    out->count = 0;
    for (int i = 1; i < in->count; i += 1) {
        memcpy(out->items[out->count], in->items[i], TOKEN_LEN);
        out->count += 1;
    }
}

bool parse_integer(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!is_digit(ch)) {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000000000000LL) {
            return false;
        }
        index += 1;
    }
    *out = negative ? -value : value;
    return true;
}

bool parse_size(const char *text, long long *out) {
    long long value = 0;
    if (!parse_integer(text, &value)) {
        return false;
    }
    if (value < 0 || value > MAX_SIZE) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_count(const char *text, long long *out) {
    long long value = 0;
    if (!parse_integer(text, &value)) {
        return false;
    }
    if (value < 0 || value > MAX_COUNT) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_id(const char *text) {
    int length = (int)strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        if (!(is_alnum(ch) || ch == '_' || ch == '.' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_path(const char *text) {
    int length = (int)strlen(text);
    if (length == 0 || length > MAX_PATH_LEN) {
        return false;
    }
    if (strcmp(text, "/") == 0) {
        return false;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = text[i];
        if (!(is_alnum(ch) || ch == '.' || ch == '_' || ch == '/' || ch == '-')) {
            return false;
        }
    }
    return true;
}

void extract_ext(const char *path, char *out) {
    int slash = -1;
    int dot = -1;
    for (int i = 0; path[i] != '\0'; i += 1) {
        if (path[i] == '/') {
            slash = i;
        }
    }
    int start = slash + 1;
    for (int i = start; path[i] != '\0'; i += 1) {
        if (path[i] == '.') {
            dot = i;
        }
    }
    if (dot <= start || path[dot + 1] == '\0') {
        strcpy(out, "(none)");
        return;
    }
    int pos = 0;
    for (int i = dot + 1; path[i] != '\0' && pos < MAX_PATH_LEN; i += 1) {
        char ch = path[i];
        if (ch >= 'A' && ch <= 'Z') {
            out[pos] = (char)(ch - 'A' + 'a');
        } else {
            out[pos] = ch;
        }
        pos += 1;
    }
    out[pos] = '\0';
}

void lines_init(Lines *lines) {
    lines->items = NULL;
    lines->count = 0;
    lines->cap = 0;
}

void lines_free(Lines *lines) {
    for (int i = 0; i < lines->count; i += 1) {
        free(lines->items[i]);
    }
    free(lines->items);
    lines->items = NULL;
    lines->count = 0;
    lines->cap = 0;
}

void lines_push(Lines *lines, const char *text) {
    if (lines->count >= lines->cap) {
        int next = lines->cap == 0 ? 4 : lines->cap * 2;
        char **grown = (char **)realloc(lines->items, sizeof(char *) * (size_t)next);
        if (grown == NULL) {
            return;
        }
        lines->items = grown;
        lines->cap = next;
    }
    size_t length = strlen(text);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, text, length + 1);
    lines->items[lines->count] = copy;
    lines->count += 1;
}

void lines_pushf(Lines *lines, const char *fmt, ...) {
    char buffer[512];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    lines_push(lines, buffer);
}
