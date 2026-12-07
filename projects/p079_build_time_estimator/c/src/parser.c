#include "app.h"

#include <ctype.h>

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            cursor++;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
    }
    return count;
}

int parse_nonneg(const char *text, ll *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (strlen(text) > 18) {
        return 0;
    }
    ll parsed = 0;
    int index = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!isdigit((unsigned char)ch)) {
            return 0;
        }
        parsed = parsed * 10 + (ll)(ch - '0');
        index++;
    }
    *value = parsed;
    return 1;
}

int parse_positive(const char *text, ll *value) {
    ll parsed = 0;
    if (!parse_nonneg(text, &parsed)) {
        return 0;
    }
    if (parsed <= 0) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL || text[0] == '\0' || strlen(text) > ID_LENGTH) {
        return 0;
    }
    int index = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return 0;
        }
        index++;
    }
    return 1;
}

int field_index(const char *name) {
    if (strcmp(name, "modules") == 0) {
        return 0;
    }
    if (strcmp(name, "loc") == 0) {
        return 1;
    }
    if (strcmp(name, "complexity") == 0) {
        return 2;
    }
    if (strcmp(name, "team") == 0) {
        return 3;
    }
    return -1;
}

int in_range(ll value, ll low, ll high) {
    if (value < low || value > high) {
        return 0;
    }
    return 1;
}

int valid_field_value(int index, ll value) {
    if (index == 0) {
        return in_range(value, 0, 10000);
    }
    if (index == 1) {
        return in_range(value, 0, 100000000);
    }
    if (index == 2) {
        return in_range(value, 1, 100);
    }
    if (index == 3) {
        return in_range(value, 1, 256);
    }
    return 0;
}
