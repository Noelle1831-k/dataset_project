#include "app.h"

static int is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

void to_upper(char *text) {
    int i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
        i += 1;
    }
}

int parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    int digits = 0;
    long long value = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        digits += 1;
        if (digits > 9) {
            return 0;
        }
        pos += 1;
    }
    *out = (int)(value * sign);
    return 1;
}

int in_range(int value, int low, int high) {
    if (value < low) {
        return 0;
    }
    return value <= high;
}

int parse_status(const char *text, char *out) {
    char upper[16];
    copy_text(upper, sizeof(upper), text);
    to_upper(upper);
    if (strcmp(upper, "TODO") == 0 || strcmp(upper, "DOING") == 0) {
        copy_text(out, 8, upper);
        return 1;
    }
    if (strcmp(upper, "REVIEW") == 0 || strcmp(upper, "DONE") == 0) {
        copy_text(out, 8, upper);
        return 1;
    }
    return 0;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = text[i];
        if (ch == '_' || ch == '-') {
            i += 1;
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            i += 1;
            continue;
        }
        if (ch >= 'A' && ch <= 'Z') {
            i += 1;
            continue;
        }
        if (ch >= 'a' && ch <= 'z') {
            i += 1;
            continue;
        }
        return 0;
    }
    return 1;
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

void join_title(char **tokens, int start, int count, char *out, size_t out_size) {
    copy_text(out, out_size, "");
    int i = start;
    while (i < count) {
        if (i > start) {
            append_text(out, out_size, " ");
        }
        append_text(out, out_size, tokens[i]);
        i += 1;
    }
}

void copy_text(char *dst, size_t size, const char *src) {
    size_t i = 0;
    if (size == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < size) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

void append_text(char *out, size_t cap, const char *text) {
    size_t used = strlen(out);
    size_t i = 0;
    while (text[i] != '\0' && used + i + 1 < cap) {
        out[used + i] = text[i];
        i += 1;
    }
    out[used + i] = '\0';
}

void append_int(char *out, size_t cap, int value) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%d", value);
    append_text(out, cap, buffer);
}
