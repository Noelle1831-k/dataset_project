#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\v' || ch == '\f';
}

static bool is_ascii_alnum(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

ParsedCommand parse_command(char *line) {
    ParsedCommand parsed;
    parsed.argc = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (parsed.argc >= MAX_TOKENS) {
            break;
        }
        parsed.argv[parsed.argc] = &line[index];
        parsed.argc += 1;
        while (line[index] != '\0' && !is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] != '\0') {
            line[index] = '\0';
            index += 1;
        }
    }
    return parsed;
}

bool parse_signed_int(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int sign = 1;
    size_t index = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long parsed = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > MAX_MONEY) {
            return false;
        }
        index += 1;
    }
    *value = sign * parsed;
    return true;
}

bool parse_money(const char *text, long long minimum, long long *value) {
    long long parsed = 0;
    if (!parse_signed_int(text, &parsed) || parsed < minimum || parsed > MAX_MONEY) {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_positive_int(const char *text, long long *value) {
    long long parsed = 0;
    if (!parse_signed_int(text, &parsed) || parsed <= 0 || parsed > MAX_MONEY) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_category(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_CATEGORY_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        if (!is_ascii_alnum(ch) && ch != '_' && ch != '-') {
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
    if (length == 0 || length > MAX_NAME_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char code = (unsigned char)text[index];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}
