#include "app.h"

static bool is_blank(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

static bool name_char(char c) {
    if (c >= 'a' && c <= 'z') {
        return true;
    }
    if (c >= 'A' && c <= 'Z') {
        return true;
    }
    if (c >= '0' && c <= '9') {
        return true;
    }
    return c == '_' || c == '-';
}

static bool name_like(const char *text, size_t low, size_t high) {
    size_t len = strlen(text);
    size_t i = 0;
    if (len < low || len > high) {
        return false;
    }
    for (i = 0; i < len; i++) {
        if (!name_char(text[i])) {
            return false;
        }
    }
    return true;
}

int tokenize_line(const char *line, char out[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_blank(line[i])) {
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int len = 0;
        while (line[i] != '\0' && !is_blank(line[i])) {
            if (len < TOKEN_LEN - 1) {
                out[count][len] = line[i];
                len++;
            }
            i++;
        }
        out[count][len] = '\0';
        count++;
    }
    return count;
}

bool parse_int(const char *text, long long *out) {
    size_t index = 0;
    size_t digits = 0;
    long long sign = 1;
    long long value = 0;
    if (text[0] == '\0') {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    digits = strlen(text) - index;
    if (digits < 1 || digits > 9) {
        return false;
    }
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        value = value * 10 + (long long)(text[index] - '0');
        index++;
    }
    *out = sign * value;
    return true;
}

bool valid_id(const char *text) {
    return name_like(text, 1, 16);
}

bool valid_title(const char *text) {
    return name_like(text, 1, 24);
}

bool valid_label(const char *text) {
    return name_like(text, 1, 16);
}

bool valid_color(const char *text) {
    return strcmp(text, "red") == 0 || strcmp(text, "blue") == 0
        || strcmp(text, "green") == 0 || strcmp(text, "amber") == 0
        || strcmp(text, "violet") == 0;
}

bool clamp_int(const char *text, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}
