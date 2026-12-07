#include "app.h"

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
           ch == '\v' || ch == '\f';
}

static bool is_id_char(char ch) {
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (is_digit(ch)) {
        return true;
    }
    return ch == '_' || ch == '-';
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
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

bool parse_integer(const char *text, int *value) {
    size_t index = 0;
    long long result = 0;
    int sign = 1;
    int digits = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    while (text[index] != '\0') {
        char ch = text[index];
        if (!is_digit(ch)) {
            return false;
        }
        result = result * 10 + (ch - '0');
        digits += 1;
        if (result > 2147483648LL) {
            return false;
        }
        index += 1;
    }
    if (digits == 0) {
        return false;
    }
    result *= sign;
    if (result < -2147483648LL || result > 2147483647LL) {
        return false;
    }
    *value = (int)result;
    return true;
}

bool valid_id(const char *value) {
    size_t length = strlen(value);
    size_t index = 0;
    if (length < 1 || length > ID_LIMIT) {
        return false;
    }
    while (index < length) {
        if (!is_id_char(value[index])) {
            return false;
        }
        index += 1;
    }
    return true;
}

bool valid_title(const char *value) {
    size_t length = strlen(value);
    size_t index = 0;
    if (length < 1 || length > TITLE_LIMIT) {
        return false;
    }
    while (index < length) {
        if (is_space(value[index])) {
            return false;
        }
        index += 1;
    }
    return true;
}

void copy_text(char *target, size_t capacity, const char *source) {
    if (capacity == 0) {
        return;
    }
    snprintf(target, capacity, "%s", source);
}
