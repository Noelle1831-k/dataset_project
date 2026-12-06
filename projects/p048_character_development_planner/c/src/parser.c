#include "app.h"

int split_words(const char *line, char words[][MAX_TOKEN], int max_words) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' &&
               (line[index] == ' ' || line[index] == '\t' ||
                line[index] == '\n' || line[index] == '\r' ||
                line[index] == '\f' || line[index] == '\v')) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (count >= max_words) {
            return -1;
        }
        size_t used = 0;
        while (line[index] != '\0' &&
               !(line[index] == ' ' || line[index] == '\t' ||
                 line[index] == '\n' || line[index] == '\r' ||
                 line[index] == '\f' || line[index] == '\v')) {
            if (used + 1 >= MAX_TOKEN) {
                return -1;
            }
            words[count][used] = line[index];
            used += 1;
            index += 1;
        }
        words[count][used] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (token[index] == '+' || token[index] == '-') {
        negative = token[index] == '-';
        index += 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    long long value = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_name(const char *token, char *out) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 31) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    strcpy(out, token);
    return true;
}
