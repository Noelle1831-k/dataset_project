#include "app.h"

int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    int index = 0;
    while (line[index] != '\0') {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            index += 1;
            continue;
        }
        if (count >= max_tokens) {
            break;
        }
        int used = 0;
        while (line[index] != '\0') {
            ch = line[index];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
                break;
            }
            if (used < MAX_TOKEN - 1) {
                tokens[count][used] = ch;
                used += 1;
            }
            index += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    int index = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        index = 1;
    } else if (tok[0] == '+') {
        return false;
    }
    if (tok[index] == '\0') {
        return false;
    }
    long long value = 0;
    while (tok[index] != '\0') {
        char ch = tok[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
        index += 1;
    }
    *out = sign * value;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool valid_id(const char *tok) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t length = strlen(tok);
    if (length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = tok[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (i == 0 && !alnum) {
            return false;
        }
        if (!alnum && ch != '_') {
            return false;
        }
    }
    return true;
}

void upper_copy(const char *src, char *dst, int cap) {
    int index = 0;
    while (src[index] != '\0' && index < cap - 1) {
        char ch = src[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        dst[index] = ch;
        index += 1;
    }
    dst[index] = '\0';
}
