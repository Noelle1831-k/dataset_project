#include "app.h"

#define MAX_INT 1000000000LL

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_blank(const char *line) {
    size_t index = 0;
    while (line[index] != '\0') {
        if (!is_space(line[index])) {
            return false;
        }
        index += 1;
    }
    return true;
}

int tokenize(char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int used = 0;
        while (line[index] != '\0' && !is_space(line[index])) {
            if (used < TOKEN_MAX - 1) {
                tokens[count][used] = line[index];
                used += 1;
            }
            index += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}

bool parse_integer(const char *text, long long *value) {
    *value = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    } else if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long accumulated = 0;
    long long digits = 0;
    while (text[index] != '\0') {
        if (!is_digit(text[index])) {
            return false;
        }
        accumulated = accumulated * 10 + (text[index] - '0');
        if (accumulated > MAX_INT) {
            return false;
        }
        digits += 1;
        index += 1;
    }
    if (digits == 0) {
        return false;
    }
    *value = accumulated * sign;
    return true;
}

const char *parse_int_code(const char *text, long long lo, long long hi, long long *value) {
    *value = 0;
    long long parsed = 0;
    if (!parse_integer(text, &parsed)) {
        return "ERR TYPE";
    }
    if (parsed < lo || parsed > hi) {
        return "ERR RANGE";
    }
    *value = parsed;
    return "";
}

bool valid_id(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > SID_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool valid_kind(const char *text) {
    return strcmp(text, "FARM") == 0 || strcmp(text, "MINE") == 0 ||
           strcmp(text, "LUMBER") == 0 || strcmp(text, "QUARRY") == 0;
}
