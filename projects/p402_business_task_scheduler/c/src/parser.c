#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

int split_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool parse_int(const char *text, int *out) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > 12) {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (index >= length) {
        return false;
    }
    long long value = 0;
    int digits = 0;
    while (index < length) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        digits++;
        index++;
    }
    if (digits == 0) {
        return false;
    }
    value = value * (long long)sign;
    if (value < -1000000LL || value > 1000000000LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

const char *parse_domain(const char *text, int low, int high, int *out) {
    int value = 0;
    if (!parse_int(text, &value)) {
        return "SYNTAX";
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = value;
    return NULL;
}

bool is_word(const char *text, int limit) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || (int)length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

void upper_word(const char *src, char *dest, size_t size) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < size) {
        char ch = src[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dest[index] = ch;
        index++;
    }
    dest[index] = '\0';
}

const char *parse_status(const char *text) {
    char word[TITLE_LIMIT + 1];
    upper_word(text, word, sizeof word);
    if (strcmp(word, "ALL") == 0) {
        return "ALL";
    }
    if (strcmp(word, "OPEN") == 0) {
        return "OPEN";
    }
    if (strcmp(word, "ACTIVE") == 0) {
        return "ACTIVE";
    }
    if (strcmp(word, "DONE") == 0) {
        return "DONE";
    }
    return NULL;
}

void emit_error(const char *code) {
    printf("ERR %s\n", code);
}
