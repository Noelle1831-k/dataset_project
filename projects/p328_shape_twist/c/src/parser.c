#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

void tokenize_line(const char *line, Tokens *out) {
    int count = 0;
    int length = 0;
    char current[TOKEN_LEN];
    for (int i = 0; line[i] != '\0'; i++) {
        char ch = line[i];
        if (is_space_char(ch)) {
            if (length > 0) {
                current[length] = '\0';
                if (count < MAX_TOKENS) {
                    strcpy(out->items[count], current);
                    count++;
                }
                length = 0;
            }
            continue;
        }
        if (length < TOKEN_LEN - 1) {
            current[length] = ch;
            length++;
        }
    }
    if (length > 0 && count < MAX_TOKENS) {
        current[length] = '\0';
        strcpy(out->items[count], current);
        count++;
    }
    out->count = count;
}

void uppercase_token(char *text) {
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}

int parse_int(const char *token, int *value) {
    const char *cursor = token;
    int sign = 1;
    int digits = 0;
    int result = 0;
    if (*cursor == '\0') {
        return 0;
    }
    if (*cursor == '-') {
        sign = -1;
        cursor++;
    }
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        char ch = *cursor;
        if (ch < '0' || ch > '9') {
            return 0;
        }
        result = result * 10 + (ch - '0');
        digits++;
        if (digits > 7) {
            return 0;
        }
        cursor++;
    }
    result = result * sign;
    if (result < MIN_INT || result > MAX_INT) {
        return 0;
    }
    *value = result;
    return 1;
}

int parse_bounded(const char *token, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int(token, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_id(const char *token) {
    int length = (int)strlen(token);
    if (length < 1 || length > MAX_ID_LEN) {
        return 0;
    }
    for (int i = 0; i < length; i++) {
        char ch = token[i];
        if (ch >= 'A' && ch <= 'Z') {
            continue;
        }
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int parse_kind(const char *token, char *kind) {
    char text[TOKEN_LEN];
    strcpy(text, token);
    uppercase_token(text);
    if (strlen(text) != 1) {
        return 0;
    }
    char value = text[0];
    if (value != 'S' && value != 'T' && value != 'C') {
        return 0;
    }
    *kind = value;
    return 1;
}

int parse_mask(const char *token) {
    static const char *NAMES[MASK_COUNT] = {"FULL", "RING", "DIAG", "CORNER", "HALF"};
    char text[TOKEN_LEN];
    strcpy(text, token);
    uppercase_token(text);
    for (int i = 0; i < MASK_COUNT; i++) {
        if (strcmp(text, NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int parse_rect(const Tokens *tokens, int start, int width, int height, int rect[4]) {
    if (tokens->count < start + 4) {
        return 0;
    }
    for (int offset = 0; offset < 4; offset++) {
        if (!parse_bounded(tokens->items[start + offset], 0, MAX_INT, &rect[offset])) {
            return 0;
        }
    }
    if (rect[0] > rect[2] || rect[1] > rect[3]) {
        return 0;
    }
    if (rect[2] >= width || rect[3] >= height) {
        return 0;
    }
    return 1;
}
