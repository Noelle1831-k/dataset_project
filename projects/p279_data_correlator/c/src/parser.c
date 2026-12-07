#include "app.h"

const char *ERR_SYNTAX = "ERR SYNTAX";
const char *ERR_ARG = "ERR ARG";
const char *ERR_EXISTS = "ERR EXISTS";
const char *ERR_NO_DS = "ERR NO_DS";
const char *ERR_FULL = "ERR FULL";
const char *ERR_RANGE = "ERR RANGE";
const char *ERR_SMALL = "ERR SMALL";
const char *ERR_DEGENERATE = "ERR DEGENERATE";
const char *ERR_EMPTY = "ERR EMPTY";
const char *ERR_LIMIT = "ERR LIMIT";
const char *ERR_UNKNOWN = "ERR UNKNOWN";

static int is_sep(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_tokens(char *line, char *toks[], int max) {
    int count = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && is_sep(line[i])) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        if (count >= max) {
            break;
        }
        toks[count] = &line[i];
        count += 1;
        while (i < len && !is_sep(line[i])) {
            i += 1;
        }
        if (i < len) {
            line[i] = '\0';
            i += 1;
        }
    }
    return count;
}

int parse_number(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    for (size_t i = pos; text[i] != '\0'; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 1000000000000LL) {
            return 0;
        }
    }
    *out = sign * value;
    return 1;
}

int parse_coord(const char *text, int *out) {
    long long value = 0;
    if (!parse_number(text, &value)) {
        return 0;
    }
    if (value < -MAX_COORD || value > MAX_COORD) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_positive(const char *text, int lo, int hi, int *out) {
    long long value = 0;
    if (!parse_number(text, &value)) {
        return 0;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_name(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t len = strlen(text);
    if (len == 0 || len > MAX_NAME) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = text[i];
        bool low = ch >= 'a' && ch <= 'z';
        bool up = ch >= 'A' && ch <= 'Z';
        bool dig = ch >= '0' && ch <= '9';
        if (!(low || up || dig || ch == '_')) {
            return 0;
        }
    }
    return 1;
}
