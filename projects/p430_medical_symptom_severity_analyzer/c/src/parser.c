#include "app.h"

bool parse_integer(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int sign = 1;
    size_t start = 0;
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
    size_t index = start;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    *value = (int)(total * sign);
    return true;
}

bool is_sym(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > MAX_SYM_LEN) {
        return false;
    }
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (size_t index = 1; index < length; index += 1) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_day(int value) {
    return value >= 1 && value <= 10000;
}

bool valid_severity(int value) {
    return value >= 0 && value <= 10;
}

bool valid_duration(int value) {
    return value >= 0 && value <= 1440;
}

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] == ' ' || line[pos] == '\t' || line[pos] == '\r' ||
               line[pos] == '\n') {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return count;
        }
        size_t used = 0;
        while (line[pos] != '\0' && line[pos] != ' ' && line[pos] != '\t' &&
               line[pos] != '\r' && line[pos] != '\n') {
            if (used + 1 < TOKEN_LEN) {
                tokens[count][used] = line[pos];
                used += 1;
            }
            pos += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}
