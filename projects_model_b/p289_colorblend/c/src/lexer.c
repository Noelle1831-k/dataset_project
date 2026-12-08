#include "common.h"

int lex_split(char *line, char *tokens[], int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            return -1;
        }
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

const char *lex_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = text;
    int64_t value = 0;
    bool overflow = false;
    if (*cursor == '\0') {
        return "BAD_INT";
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return "BAD_INT";
        }
        cursor++;
    }
    for (cursor = text; *cursor != '\0'; cursor++) {
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > high) {
            overflow = true;
            break;
        }
    }
    if (overflow || value < low) {
        return "RANGE";
    }
    *out = value;
    return NULL;
}

const char *lex_id(const char *text) {
    size_t length = strlen(text);
    size_t index;
    if (length == 0 || length > 16) {
        return "BAD_ID";
    }
    for (index = 0; index < length; index++) {
        char ch = text[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return "BAD_ID";
        }
    }
    return NULL;
}

const char *lex_color(const char *text, char out[COLOR_CAP]) {
    size_t index;
    if (strlen(text) != 7 || text[0] != '#') {
        return "BAD_COLOR";
    }
    out[0] = '#';
    for (index = 1; index < 7; index++) {
        char ch = text[index];
        bool hex = (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'F') ||
                   (ch >= 'a' && ch <= 'f');
        if (!hex) {
            return "BAD_COLOR";
        }
        out[index] = (char)toupper((unsigned char)ch);
    }
    out[7] = '\0';
    return NULL;
}

const char *lex_direction(const char *text) {
    if (strcmp(text, "horizontal") == 0 || strcmp(text, "vertical") == 0 ||
        strcmp(text, "diagonal") == 0 || strcmp(text, "radial") == 0) {
        return NULL;
    }
    return "BAD_DIRECTION";
}

const char *lex_pair(char *token, char **key, char **value) {
    char *equals = strchr(token, '=');
    if (equals == NULL || equals == token || equals[1] == '\0' ||
        strchr(equals + 1, '=') != NULL) {
        return "BAD_ARG";
    }
    *equals = '\0';
    *key = token;
    *value = equals + 1;
    return NULL;
}

bool lex_ieq(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return false;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}
