#include "app.h"

static const char *const kClassNames[4] = {
    "SCOUT", "CRUISER", "HAULER", "DREADNOUGHT"
};

int tokenize_line(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens) {
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        char ch = line[pos];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            pos += 1;
            continue;
        }
        size_t length = 0;
        while (line[pos] != '\0') {
            ch = line[pos];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            if (length + 1 < MAX_TOKEN_LEN) {
                tokens[count][length] = ch;
                length += 1;
            }
            pos += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
        if (count >= max_tokens) {
            break;
        }
    }
    return count;
}

void to_upper(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
        i += 1;
    }
}

bool parse_int(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t pos = 0;
    bool negative = false;
    if (token[0] == '-') {
        negative = true;
        pos = 1;
    } else if (token[0] == '+') {
        pos = 1;
    }
    if (token[pos] == '\0') {
        return false;
    }
    long long value = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 100000000) {
            return false;
        }
        pos += 1;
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

int class_index(const char *token) {
    char name[MAX_TOKEN_LEN];
    size_t i = 0;
    while (token[i] != '\0' && i + 1 < MAX_TOKEN_LEN) {
        name[i] = token[i];
        i += 1;
    }
    name[i] = '\0';
    to_upper(name);
    for (int idx = 0; idx < 4; idx += 1) {
        if (strcmp(name, kClassNames[idx]) == 0) {
            return idx;
        }
    }
    return -1;
}
