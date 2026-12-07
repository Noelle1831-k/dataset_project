#include "app.h"

bool is_role(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    return strcmp(tok, "FWD") == 0 || strcmp(tok, "MID") == 0 ||
           strcmp(tok, "DEF") == 0 || strcmp(tok, "GK") == 0;
}

bool is_name(const char *tok) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len < 1 || len > 16) {
        return false;
    }
    for (size_t index = 0; index < len; index += 1) {
        char ch = tok[index];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return false;
        }
    }
    return true;
}

int clamp_int(int value, int lo, int hi) {
    if (value < lo) {
        return lo;
    }
    if (value > hi) {
        return hi;
    }
    return value;
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_bounded(const char *tok, int lo, int hi, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        return false;
    }
    if (tok[0] == '+') {
        start = 1;
        if (tok[1] == '\0') {
            return false;
        }
    }
    size_t len = strlen(tok);
    size_t digits = len - start;
    if (digits < 1 || digits > 9) {
        return false;
    }
    for (size_t index = start; index < len; index += 1) {
        if (tok[index] < '0' || tok[index] > '9') {
            return false;
        }
    }
    long value = strtol(tok + start, NULL, 10);
    if (value < (long)lo || value > (long)hi) {
        return false;
    }
    *out = (int)value;
    return true;
}
