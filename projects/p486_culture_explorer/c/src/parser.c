#include "app.h"

static bool is_space_char(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == '\v' || c == '\f';
}

int tokenize_line(const char *line, char out[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space_char(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t len = 0;
        while (line[i] != '\0' && !is_space_char(line[i])) {
            if (len + 1 < TOKEN_MAX) {
                out[count][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        out[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool parse_integer(const char *tok, int *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t i = 0;
    int sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (tok[i] == '\0') {
        return false;
    }
    long long total = 0;
    while (tok[i] != '\0') {
        if (tok[i] < '0' || tok[i] > '9') {
            return false;
        }
        total = total * 10 + (tok[i] - '0');
        if (total > INT_LIMIT) {
            return false;
        }
        i += 1;
    }
    *out = (int)(sign * total);
    return true;
}

bool is_word(const char *tok, size_t maxlen) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > maxlen) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char c = tok[i];
        bool alnum = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9');
        if (!alnum && c != '-' && c != '_') {
            return false;
        }
    }
    return true;
}

bool is_medium(const char *tok) {
    return strcmp(tok, "LIT") == 0 || strcmp(tok, "MUS") == 0 || strcmp(tok, "ART") == 0 ||
           strcmp(tok, "FILM") == 0;
}

bool is_star(const char *tok) {
    return strcmp(tok, "*") == 0;
}

bool valid_year(int v) {
    return v >= 1000 && v <= 2100;
}

bool valid_score(int v) {
    return v >= 0 && v <= 100;
}
