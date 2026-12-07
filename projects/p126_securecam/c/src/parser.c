#include "app.h"

#include <ctype.h>

void tokenize_line(char *line, TokenList *out) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        char *start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
        if (count < TOKEN_MAX) {
            out->items[count] = start;
        }
        count += 1;
    }
    out->count = count;
}

int is_valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    int n = (int)strlen(text);
    if (n == 0 || n > ID_MAX_LEN) {
        return 0;
    }
    for (int i = 0; i < n; i += 1) {
        char ch = text[i];
        if ((ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z')) {
            continue;
        }
        if ((ch >= 'a' && ch <= 'z') || ch == '_' || ch == '-') {
            continue;
        }
        if (ch == ':') {
            continue;
        }
        return 0;
    }
    return 1;
}

int is_valid_kind(const char *text) {
    if (text == NULL) {
        return 0;
    }
    if (strcmp(text, "MOTION") == 0 || strcmp(text, "TAMPER") == 0) {
        return 1;
    }
    if (strcmp(text, "BREACH") == 0 || strcmp(text, "AUTH") == 0) {
        return 1;
    }
    return strcmp(text, "OFFLINE") == 0;
}

ParsedInt parse_int(const char *text) {
    ParsedInt result;
    result.ok = 0;
    result.value = 0;
    if (text == NULL || text[0] == '\0') {
        return result;
    }
    int start = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        start = 1;
    } else if (text[0] == '+') {
        start = 1;
    }
    if (text[start] == '\0') {
        return result;
    }
    int value = 0;
    while (text[start] != '\0') {
        char ch = text[start];
        if (ch < '0' || ch > '9') {
            return result;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_ABS_LIMIT) {
            return result;
        }
        start += 1;
    }
    result.ok = 1;
    result.value = sign * value;
    return result;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

Bounded parse_bounded(const char *text, int low, int high) {
    Bounded bound;
    bound.ok = 0;
    bound.value = 0;
    bound.code = NULL;
    ParsedInt parsed = parse_int(text);
    if (!parsed.ok) {
        bound.code = "ERR BAD_INT";
        return bound;
    }
    if (!in_range(parsed.value, low, high)) {
        bound.code = "ERR RANGE";
        return bound;
    }
    bound.ok = 1;
    bound.value = parsed.value;
    return bound;
}
