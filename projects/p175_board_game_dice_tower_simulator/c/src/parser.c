#include "app.h"
#include <ctype.h>

int app_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = &line[i];
        count += 1;
        while (i < len && !isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (i < len) {
            line[i] = '\0';
            i += 1;
        }
    }
    return count;
}

bool app_is_blank(const char *line) {
    size_t i = 0;
    while (line[i] != '\0') {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool app_parse_ll(const char *text, long long *value) {
    size_t i = 0;
    bool neg = false;
    long long acc = 0;
    if (text[0] == '\0') {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        neg = text[0] == '-';
        i = 1;
        if (text[1] == '\0') {
            return false;
        }
    }
    while (text[i] != '\0') {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
        if (acc > 1000000000000000000LL) {
            return false;
        }
        i += 1;
    }
    *value = neg ? -acc : acc;
    return true;
}

bool app_require_range(const char *text, long long low, long long high, long long *value) {
    long long parsed = 0;
    if (!app_parse_ll(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool app_parse_name(const char *text, char *out, size_t cap) {
    size_t len = strlen(text);
    size_t i = 0;
    if (len < 1 || len > 24 || len >= cap) {
        return false;
    }
    while (i < len) {
        unsigned char ch = (unsigned char)text[i];
        if (ch < 33 || ch > 126) {
            return false;
        }
        out[i] = text[i];
        i += 1;
    }
    out[len] = '\0';
    return true;
}

void app_upper_copy(const char *src, char *out, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        out[i] = (char)toupper((unsigned char)src[i]);
        i += 1;
    }
    out[i] = '\0';
}
