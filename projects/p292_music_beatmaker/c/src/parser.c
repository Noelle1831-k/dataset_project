#include "app.h"

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parse_int_strict(const char *token, int *value) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    size_t index = 0;
    int sign = 1;
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long parsed = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (!isdigit((unsigned char)ch)) {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000000LL) {
            return 0;
        }
        index += 1;
    }
    *value = (int)(parsed * sign);
    return 1;
}

int is_id(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 20) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int is_sound(const char *token) {
    size_t length = strlen(token);
    if (length == 0 || length > 16) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        if (!islower((unsigned char)ch) && !isdigit((unsigned char)ch) && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int is_field(const char *token) {
    return strcmp(token, "sound") == 0 || strcmp(token, "step") == 0
        || strcmp(token, "vel") == 0;
}

int bounded(const char *token, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int_strict(token, &parsed)) {
        return 1;
    }
    if (parsed < low || parsed > high) {
        return 2;
    }
    *value = parsed;
    return 0;
}
