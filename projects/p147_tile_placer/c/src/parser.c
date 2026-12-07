#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            *p = '\0';
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = p;
            count += 1;
        }
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
    }
    return count;
}

bool parse_int(const char *text, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int i = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        i = 1;
    }
    if (text[i] == '\0') {
        return false;
    }
    long long value = 0;
    for (; text[i] != '\0'; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            return false;
        }
    }
    value *= sign;
    if (value < -2147483647LL - 1 || value > 2147483647LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

int parse_pid(const char *text) {
    if (text == NULL) {
        return -1;
    }
    if (strlen(text) < 2 || text[0] != 'P') {
        return -1;
    }
    int num = 0;
    if (!parse_int(text + 1, &num)) {
        return -1;
    }
    if (num < 1) {
        return -1;
    }
    return num;
}

int parse_range(const char *text, int lo, int hi) {
    int num = 0;
    if (!parse_int(text, &num)) {
        return -1;
    }
    if (num < lo || num > hi) {
        return -1;
    }
    return num;
}

bool parse_coord_pair(const char *rtext, const char *ctext, int *r, int *c) {
    *r = parse_range(rtext, 0, BOARD_SIZE - 1);
    *c = parse_range(ctext, 0, BOARD_SIZE - 1);
    if (*r < 0 || *c < 0) {
        return false;
    }
    return true;
}

bool parse_cell(const char *text, int *r, int *c) {
    const char *comma = strchr(text, ',');
    if (comma == NULL) {
        return false;
    }
    if (strchr(comma + 1, ',') != NULL) {
        return false;
    }
    char left[TOKEN_LEN];
    char right[TOKEN_LEN];
    size_t llen = (size_t)(comma - text);
    size_t rlen = strlen(comma + 1);
    if (llen >= TOKEN_LEN || rlen >= TOKEN_LEN) {
        return false;
    }
    memcpy(left, text, llen);
    left[llen] = '\0';
    memcpy(right, comma + 1, rlen);
    right[rlen] = '\0';
    return parse_coord_pair(left, right, r, c);
}

bool parse_tile(const char *text, char *tile, int *value) {
    if (text == NULL || strlen(text) != 1) {
        return false;
    }
    char ch = text[0];
    if (ch < 'A' || ch > 'E') {
        return false;
    }
    *tile = ch;
    *value = ch - 'A' + 1;
    return true;
}
