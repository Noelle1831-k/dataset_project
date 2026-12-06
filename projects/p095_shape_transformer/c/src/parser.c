#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

int tokenize_line(const char *line, char toks[][MAX_TOKEN_LEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            if (length < MAX_TOKEN_LEN - 1) {
                toks[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        toks[count][length] = '\0';
        count += 1;
        if (count >= max_tokens) {
            break;
        }
    }
    return count;
}

int parse_integer(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    int negative = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long parsed = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > MAX_INT) {
            return 0;
        }
        pos += 1;
    }
    *value = negative ? -parsed : parsed;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return 0;
    }
    size_t i;
    for (i = 0; i < length; i += 1) {
        char ch = text[i];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int valid_kind(const char *text) {
    return strcmp(text, "rect") == 0 || strcmp(text, "circle") == 0 || strcmp(text, "tri") == 0;
}

int valid_op(const char *text) {
    return strcmp(text, "MOVE") == 0 || strcmp(text, "SCALE") == 0 ||
           strcmp(text, "ROTATE") == 0 || strcmp(text, "SKEW") == 0;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}
