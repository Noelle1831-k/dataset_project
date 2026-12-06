#include "app.h"

const char *const LANGS[LANGUAGE_COUNT] = {
    "py", "js", "cpp", "c", "java", "go", "rust", "ts"
};

int is_token(const char *text) {
    int length = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    while (text[length] != '\0') {
        char ch = text[length];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_' || ch == '-')) {
            return 0;
        }
        length += 1;
        if (length > MAX_TITLE) {
            return 0;
        }
    }
    return 1;
}

int parse_integer(const char *text, int low, int high, int *value) {
    int pos = 0;
    int sign = 1;
    long long parsed = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000LL) {
            return 0;
        }
        pos += 1;
    }
    parsed *= sign;
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_lang(const char *text, int wildcard, char *out, size_t cap) {
    int index = 0;
    if (wildcard && strcmp(text, "*") == 0) {
        snprintf(out, cap, "*");
        return 1;
    }
    while (index < LANGUAGE_COUNT) {
        if (strcmp(LANGS[index], text) == 0) {
            snprintf(out, cap, "%s", text);
            return 1;
        }
        index += 1;
    }
    return 0;
}

int split_line(char *line, char **parts, int max_parts) {
    int count = 0;
    int pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (count >= max_parts) {
            break;
        }
        parts[count] = &line[pos];
        count += 1;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] != '\0') {
            line[pos] = '\0';
            pos += 1;
        }
    }
    return count;
}

void command_name(const char *text, char *out, size_t cap) {
    size_t pos = 0;
    while (text[pos] != '\0' && pos + 1 < cap) {
        out[pos] = (char)toupper((unsigned char)text[pos]);
        pos += 1;
    }
    out[pos] = '\0';
}
