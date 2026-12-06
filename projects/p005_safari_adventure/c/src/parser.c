#include "app.h"

void copy_text(char *dest, size_t cap, const char *source) {
    if (cap == 0) {
        return;
    }
    size_t index = 0;
    while (index + 1 < cap && source[index] != '\0') {
        dest[index] = source[index];
        index += 1;
    }
    dest[index] = '\0';
}

bool parse_int(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    long long total = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            total = 1000000001LL;
        }
        index += 1;
    }
    *value = (int)(total * sign);
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

bool valid_terrain(const char *token) {
    return strcmp(token, "savanna") == 0 || strcmp(token, "delta") == 0 || strcmp(token, "highland") == 0;
}

bool valid_word(const char *token, int max_len, bool dash) {
    int length = 0;
    while (token[length] != '\0') {
        length += 1;
    }
    if (length == 0 || length > max_len) {
        return false;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = token[index];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (!(alnum || ch == '_' || (dash && ch == '-'))) {
            return false;
        }
    }
    return true;
}

int tokenize(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens) {
    int count = 0;
    int used = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        used = 0;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\r' && *cursor != '\n') {
            if (used + 1 < MAX_TOKEN_LEN) {
                tokens[count][used] = *cursor;
                used += 1;
            }
            cursor += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}
