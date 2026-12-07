#include "app.h"

#include <ctype.h>

static bool copy_word(char *dst, const char *src, size_t len) {
    if (len >= MAX_WORD) {
        return false;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
    return true;
}

static int tokenize_line(const char *line, char tokens[][MAX_WORD]) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        size_t start = index;
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (count >= MAX_TOKENS) {
            return -1;
        }
        if (!copy_word(tokens[count], line + start, index - start)) {
            return -1;
        }
        count += 1;
    }
    return count;
}

const char *error_name(int code) {
    if (code == ERR_SYNTAX) {
        return "SYNTAX";
    }
    if (code == ERR_ARG) {
        return "ARG";
    }
    if (code == ERR_EXISTS) {
        return "EXISTS";
    }
    if (code == ERR_NOT_FOUND) {
        return "NOT_FOUND";
    }
    if (code == ERR_EMPTY_HISTORY) {
        return "EMPTY_HISTORY";
    }
    return "SYNTAX";
}

bool is_identifier(const char *value) {
    size_t length = strlen(value);
    if (length == 0 || length > MAX_TOKEN) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = value[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        bool punct = ch == '_' || ch == '-' || ch == '.';
        if (!alpha && !digit && !punct) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *value, long long low, long long high, long long *out) {
    if (value == NULL || value[0] == '\0') {
        return false;
    }
    size_t index = value[0] == '-' ? 1 : 0;
    if (value[index] == '\0') {
        return false;
    }
    long long number = 0;
    while (value[index] != '\0') {
        char ch = value[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (number > 100000000000000LL) {
            return false;
        }
        number = number * 10 + (long long)(ch - '0');
        index += 1;
    }
    if (value[0] == '-') {
        number = -number;
    }
    if (number < low || number > high) {
        return false;
    }
    *out = number;
    return true;
}

bool decode_command(const char *line, Decoded *out) {
    char tokens[MAX_TOKENS][MAX_WORD];
    int count = tokenize_line(line, tokens);
    out->blank = false;
    out->valid = false;
    out->argc = 0;
    if (count == 0) {
        out->blank = true;
        return false;
    }
    if (count < 0) {
        return true;
    }
    if (!is_identifier(tokens[0])) {
        return true;
    }
    size_t length = strlen(tokens[0]);
    for (size_t i = 0; i < length; i += 1) {
        out->command[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    out->command[length] = '\0';
    out->argc = count - 1;
    for (int i = 0; i < out->argc; i += 1) {
        strcpy(out->args[i], tokens[i + 1]);
    }
    out->valid = true;
    return true;
}
