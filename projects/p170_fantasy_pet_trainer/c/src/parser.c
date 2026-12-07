#include "app.h"

static bool space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

static bool alpha_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !space_char(*cursor)) {
            if (length < MAX_TOKEN - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_id(const char *token, char *value) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        if (!alpha_char(ch) && !digit_char(ch) && ch != '_') {
            return 0;
        }
    }
    strcpy(value, token);
    return 1;
}

int parse_integer(const char *token, int low, int high, int *value) {
    size_t length = strlen(token);
    if (length < 1 || length > 12) {
        return 0;
    }
    size_t start = 0;
    if (token[0] == '-') {
        start = 1;
    }
    if (start == length) {
        return 0;
    }
    long long number = 0;
    for (size_t i = start; i < length; i += 1) {
        char ch = token[i];
        if (!digit_char(ch)) {
            return 0;
        }
        number = number * 10 + (ch - '0');
    }
    if (start == 1) {
        number = -number;
    }
    if (number < low || number > high) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

int parse_species(const char *token, bool allow_all, char *value) {
    if (allow_all && strcmp(token, "all") == 0) {
        strcpy(value, "all");
        return 1;
    }
    if (strcmp(token, "dragon") == 0 || strcmp(token, "unicorn") == 0 ||
        strcmp(token, "phoenix") == 0) {
        strcpy(value, token);
        return 1;
    }
    return 0;
}

int parse_skill(const char *token, char *value) {
    if (strcmp(token, "fly") == 0 || strcmp(token, "race") == 0 ||
        strcmp(token, "battle") == 0) {
        strcpy(value, token);
        return 1;
    }
    return 0;
}

void command_upper(const char *token, char *value, size_t capacity) {
    size_t i = 0;
    while (token[i] != '\0' && i + 1 < capacity) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        value[i] = ch;
        i += 1;
    }
    value[i] = '\0';
}
