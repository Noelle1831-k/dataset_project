#include "app.h"

static int is_name_start(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    return ch == '_';
}

static int is_name_part(char ch) {
    if (is_name_start(ch)) {
        return 1;
    }
    return ch >= '0' && ch <= '9';
}

static int is_tag_start(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static int is_tag_part(char ch) {
    if (is_tag_start(ch)) {
        return 1;
    }
    return (ch >= '0' && ch <= '9') || ch == '_';
}

int tokenize(char *line, char *tok[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tok[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *text, long *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (text[start] == '\0') {
        return 0;
    }
    int digits = 0;
    size_t i = start;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        digits += 1;
        i += 1;
    }
    if (digits > 10) {
        return 0;
    }
    long value = 0;
    for (i = start; text[i] != '\0'; i += 1) {
        value = value * 10 + (text[i] - '0');
    }
    if (start == 1) {
        value = -value;
    }
    if (value < -INT_LIMIT || value > INT_LIMIT) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_name(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > 24) {
        return 0;
    }
    if (!is_name_start(text[0])) {
        return 0;
    }
    size_t i = 1;
    while (i < len) {
        if (!is_name_part(text[i])) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int valid_tag(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > 16) {
        return 0;
    }
    if (!is_tag_start(text[0])) {
        return 0;
    }
    size_t i = 1;
    while (i < len) {
        if (!is_tag_part(text[i])) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int role_index(const char *text) {
    char upper[16];
    size_t len = strlen(text);
    if (len == 0 || len >= sizeof(upper)) {
        return -1;
    }
    size_t i = 0;
    while (i < len) {
        upper[i] = (char)toupper((unsigned char)text[i]);
        i += 1;
    }
    upper[len] = '\0';
    for (i = 0; i < 4; i += 1) {
        if (strcmp(upper, ROLE_NAMES[i]) == 0) {
            return (int)i;
        }
    }
    return -1;
}

int in_range(long value, long low, long high) {
    return value >= low && value <= high;
}
