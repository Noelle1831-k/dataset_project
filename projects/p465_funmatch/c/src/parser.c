#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

void trim_line(char *line) {
    size_t len = strlen(line);
    size_t start = 0;
    while (len > 0 && is_space_char(line[len - 1])) {
        line[len - 1] = '\0';
        len -= 1;
    }
    while (start < len && is_space_char(line[start])) {
        start += 1;
    }
    if (start > 0) {
        memmove(line, line + start, len - start + 1);
    }
}

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    trim_line(line);
    while (*cursor != '\0') {
        while (is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
        }
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    if (count > max_tokens) {
        count = max_tokens;
    }
    return count;
}

int parse_int(const char *text, int *value) {
    size_t len = 0;
    size_t i = 0;
    long long acc = 0;
    int negative = 0;
    if (text == NULL) {
        return 0;
    }
    len = strlen(text);
    if (len == 0 || len > 12) {
        return 0;
    }
    if (text[0] == '-' || text[0] == '+') {
        negative = text[0] == '-';
        i = 1;
    }
    if (i >= len) {
        return 0;
    }
    while (i < len) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > INT_LIMIT) {
            return 0;
        }
        i += 1;
    }
    *value = (int)(negative ? -acc : acc);
    return 1;
}

int valid_id(const char *text) {
    size_t len = 0;
    size_t i = 0;
    if (text == NULL) {
        return 0;
    }
    len = strlen(text);
    if (len == 0 || len > 16) {
        return 0;
    }
    while (i < len) {
        char ch = text[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-' && ch != '.') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int arity_ok(int count, int low, int high) {
    if (count < low) {
        return 0;
    }
    return count <= high;
}

int parse_index(const char *text, int limit) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return -1;
    }
    if (value < 0 || value >= limit) {
        return -1;
    }
    return value;
}

void upper_text(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        text[i] = (char)toupper((unsigned char)text[i]);
        i += 1;
    }
}

void copy_lower(char *dest, size_t cap, const char *src) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i < cap - 1) {
        dest[i] = (char)tolower((unsigned char)src[i]);
        i += 1;
    }
    dest[i] = '\0';
}
