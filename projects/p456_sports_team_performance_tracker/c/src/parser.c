#include "app.h"

static bool space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

static bool word_char(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ch == '_' || ch == '-';
}

int parse_line(const char *line, Tokens *out) {
    out->count = 0;
    int index = 0;
    while (line[index] != '\0') {
        if (space_char(line[index])) {
            index += 1;
            continue;
        }
        if (out->count >= MAX_TOKENS) {
            break;
        }
        int length = 0;
        while (line[index] != '\0' && !space_char(line[index])) {
            if (length < TOKEN_LEN - 1) {
                out->tokens[out->count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        out->tokens[out->count][length] = '\0';
        out->count += 1;
    }
    if (out->count > 0) {
        char *verb = out->tokens[0];
        for (int i = 0; verb[i] != '\0'; i += 1) {
            if (verb[i] >= 'a' && verb[i] <= 'z') {
                verb[i] = (char)(verb[i] - 32);
            }
        }
    }
    return out->count;
}

bool parse_int(const char *text, long long *value) {
    *value = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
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
        return false;
    }
    long long total = 0;
    for (int i = start; text[i] != '\0'; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > PARSE_LIMIT) {
            return false;
        }
    }
    *value = (long long)sign * total;
    return true;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > MAX_ID_LEN) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (!word_char(text[i])) {
            return false;
        }
    }
    return true;
}

bool valid_name(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > MAX_NAME_LEN) {
        return false;
    }
    char first = text[0];
    if (!((first >= 'a' && first <= 'z') || (first >= 'A' && first <= 'Z'))) {
        return false;
    }
    for (size_t i = 1; i < length; i += 1) {
        if (!word_char(text[i])) {
            return false;
        }
    }
    return true;
}
