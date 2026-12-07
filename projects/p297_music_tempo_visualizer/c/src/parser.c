#include "app.h"

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0' && count < max_tokens) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

bool parse_int(const char *token, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int i = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        i = 1;
    }
    if (token[i] == '\0') {
        return false;
    }
    long long value = 0;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 2000000000LL) {
            return false;
        }
        i += 1;
    }
    *out = negative ? -value : value;
    return true;
}

static bool is_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool valid_track_id(const char *tid) {
    if (tid == NULL) {
        return false;
    }
    size_t len = strlen(tid);
    if (len < 1 || len > MAX_ID) {
        return false;
    }
    if (!is_letter(tid[0])) {
        return false;
    }
    size_t i = 1;
    while (i < len) {
        char ch = tid[i];
        if (!is_letter(ch) && !is_digit(ch) && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_bpm(const char *token, long long low, long long high, int *out) {
    long long value = 0;
    if (!parse_int(token, &value) || value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_ms(const char *token, long long *out) {
    long long value = 0;
    if (!parse_int(token, &value) || value < 0) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_k(const char *token, int *out) {
    long long value = 0;
    if (!parse_int(token, &value) || value < 1 || value > 1000) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool command_of(const char *token, char *out, size_t cap) {
    if (token == NULL || token[0] == '\0' || cap < 2) {
        return false;
    }
    size_t i = 0;
    while (token[i] != '\0') {
        if (i >= cap - 1) {
            return false;
        }
        char ch = (char)toupper((unsigned char)token[i]);
        if (!is_letter(ch)) {
            return false;
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
    return true;
}
