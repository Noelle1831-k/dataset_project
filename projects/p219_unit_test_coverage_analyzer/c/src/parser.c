#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    return ch == '\r' || ch == '\v' || ch == '\f';
}

int split_tokens(char *line, char *tokens[], int max) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max) {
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

bool parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int start = 0;
    if (tok[0] == '-' || tok[0] == '+') {
        start = 1;
    }
    if (tok[start] == '\0') {
        return false;
    }
    long long value = 0;
    for (int i = start; tok[i] != '\0'; i++) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000000000LL) {
            value = 100000000000000LL;
        }
    }
    *out = (tok[0] == '-') ? -value : value;
    return true;
}

bool valid_id(const char *tok) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    if ((int)strlen(tok) > MAX_ID_LEN) {
        return false;
    }
    for (int i = 0; tok[i] != '\0'; i++) {
        char ch = tok[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!ok) {
            ok = (ch >= '0' && ch <= '9') || ch == '_';
        }
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool in_line_bounds(long long value, int total) {
    return value >= 1 && value <= (long long)total;
}
