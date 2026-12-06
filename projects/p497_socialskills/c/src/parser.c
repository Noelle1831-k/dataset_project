#include "app.h"

const char *SKILLS_NAMES[SKILL_COUNT] = {"communication", "empathy", "listening"};

static int is_gap(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    if (ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

static int is_word_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return 0;
}

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    int pos = 0;
    while (line[pos] != '\0') {
        if (is_gap(line[pos])) {
            pos += 1;
            continue;
        }
        int used = 0;
        while (line[pos] != '\0' && !is_gap(line[pos])) {
            if (count < max_tokens && used < TOKEN_LEN - 1) {
                tokens[count][used] = line[pos];
                used += 1;
            }
            pos += 1;
        }
        if (count < max_tokens) {
            tokens[count][used] = '\0';
            count += 1;
        }
    }
    return count;
}

int is_uid(const char *tok) {
    int len = (int)strlen(tok);
    if (len < 1 || len > 16) {
        return 0;
    }
    for (int pos = 0; pos < len; pos += 1) {
        char ch = tok[pos];
        if (!(is_word_char(ch) || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int is_name(const char *tok) {
    int len = (int)strlen(tok);
    if (len < 1 || len > 20) {
        return 0;
    }
    for (int pos = 0; pos < len; pos += 1) {
        char ch = tok[pos];
        if (!(is_word_char(ch) || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    return 1;
}

int skill_index(const char *tok) {
    for (int col = 0; col < SKILL_COUNT; col += 1) {
        if (strcmp(tok, SKILLS_NAMES[col]) == 0) {
            return col;
        }
    }
    return -1;
}

int parse_int(const char *tok, long long *out) {
    int pos = 0;
    int sign = 1;
    if (tok[pos] == '-' || tok[pos] == '+') {
        if (tok[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (tok[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        if (value < 1000000000000LL) {
            value = value * 10 + (ch - '0');
        } else {
            value = 1000000000000LL;
        }
        pos += 1;
    }
    *out = value * sign;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
