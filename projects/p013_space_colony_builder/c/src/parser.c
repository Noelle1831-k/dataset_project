#include "app.h"

static const char *TYPE_NAMES[5] = {"HAB", "MINE", "SOLAR", "FARM", "LAB"};

int tokenize_line(const char *line, Tokens *tokens) {
    char copy[4096];
    char *token = NULL;
    tokens->count = 0;
    tokens->overflow = 0;
    snprintf(copy, sizeof(copy), "%s", line);
    token = strtok(copy, " \t\r\n");
    while (token != NULL) {
        if (tokens->count < MAX_TOKENS) {
            snprintf(tokens->items[tokens->count], MAX_TOKEN_LEN, "%s", token);
            tokens->count += 1;
        } else {
            tokens->overflow = 1;
        }
        token = strtok(NULL, " \t\r\n");
    }
    return tokens->count;
}

void normalize_word(const char *text, char *out, size_t capacity) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (text[index] != '\0' && index + 1 < capacity) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = (char)(ch - 'a' + 'A');
        } else {
            out[index] = ch;
        }
        index += 1;
    }
    out[index] = '\0';
}

int parse_integer(const char *text, int *value) {
    size_t index = 0;
    size_t start = 0;
    int negative = 0;
    long long magnitude = 0;
    if (text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    for (index = start; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        magnitude = magnitude * 10 + (long long)(ch - '0');
        if (magnitude > 1000000000LL) {
            return 0;
        }
    }
    *value = (int)(negative ? -magnitude : magnitude);
    return 1;
}

int type_index(const char *name) {
    char upper[MAX_TOKEN_LEN];
    int index = 0;
    normalize_word(name, upper, sizeof(upper));
    for (index = 0; index < 5; index += 1) {
        if (strcmp(upper, TYPE_NAMES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

const char *type_name(int type_id) {
    if (type_id < 0 || type_id >= 5) {
        return "NONE";
    }
    return TYPE_NAMES[type_id];
}

int is_planet(const char *name) {
    char upper[16];
    normalize_word(name, upper, sizeof(upper));
    if (strcmp(upper, "TERRA") == 0) {
        return 1;
    }
    if (strcmp(upper, "MARS") == 0) {
        return 1;
    }
    if (strcmp(upper, "EUROPA") == 0) {
        return 1;
    }
    return 0;
}
