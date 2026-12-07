#include "app.h"

bool tokenize(const char *line, char tokens[][TOKEN_LEN], int *count) {
    *count = 0;
    char buffer[TOKEN_LEN];
    int used = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
            ch == '\v' || ch == '\f') {
            if (used > 0) {
                buffer[used] = '\0';
                if (*count < TOKEN_MAX) {
                    memcpy(tokens[*count], buffer, (size_t)(used + 1));
                    *count += 1;
                }
                used = 0;
            }
        } else if (used < TOKEN_LEN - 1) {
            buffer[used] = ch;
            used += 1;
        }
        i += 1;
    }
    if (used > 0 && *count < TOKEN_MAX) {
        buffer[used] = '\0';
        memcpy(tokens[*count], buffer, (size_t)(used + 1));
        *count += 1;
    }
    return *count > 0;
}

bool parse_int(const char *tok, int *value) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (tok[0] == '-') {
        negative = true;
        start = 1;
    }
    if (tok[start] == '\0') {
        return false;
    }
    size_t i = start;
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        i += 1;
    }
    long long parsed = 0;
    const long long limit = 1000000000LL;
    i = start;
    while (tok[i] != '\0') {
        parsed = parsed * 10 + (long long)(tok[i] - '0');
        if (parsed > limit) {
            parsed = limit;
        }
        i += 1;
    }
    if (negative) {
        parsed = -parsed;
    }
    *value = (int)parsed;
    return true;
}

bool valid_id(const char *tok) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    return tok[0] != '#';
}

bool valid_type(const char *tok) {
    return strcmp(tok, "MALWARE") == 0 || strcmp(tok, "INTRUSION") == 0 ||
           strcmp(tok, "PHISHING") == 0 || strcmp(tok, "DDOS") == 0 ||
           strcmp(tok, "EXFIL") == 0;
}

bool severity_in_range(int value) {
    return value >= 1 && value <= 5;
}

bool score_in_range(int value) {
    return value >= 0 && value <= 1000;
}
