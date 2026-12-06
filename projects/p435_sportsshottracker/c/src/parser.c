#include "app.h"

#include <stddef.h>
#include <string.h>

int parser_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

int parser_parse_uint(const char *token, int low, int high, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int parsed = 0;
    int index = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > high) {
            return 0;
        }
        index += 1;
    }
    if (parsed < low) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parser_valid_name(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 32) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = token[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        bool extra = ch == '_' || ch == '-' || ch == '.';
        if (!letter && !digit && !extra) {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int parser_parse_type(const char *token) {
    if (strcmp(token, "2PT") == 0) {
        return 0;
    }
    if (strcmp(token, "3PT") == 0) {
        return 1;
    }
    if (strcmp(token, "FT") == 0) {
        return 2;
    }
    return -1;
}

int parser_parse_status(const char *token) {
    if (strcmp(token, "all") == 0) {
        return 0;
    }
    if (strcmp(token, "made") == 0) {
        return 1;
    }
    if (strcmp(token, "missed") == 0) {
        return 2;
    }
    return -1;
}

int parser_parse_metric(const char *token) {
    if (strcmp(token, "accuracy") == 0) {
        return 0;
    }
    if (strcmp(token, "points") == 0) {
        return 1;
    }
    if (strcmp(token, "volume") == 0) {
        return 2;
    }
    return -1;
}

int parser_parse_shot(char **tokens, int count, ShotInput *out) {
    if (count != 5) {
        return 0;
    }
    if (!parser_valid_name(tokens[0]) || !parser_valid_name(tokens[1])) {
        return 0;
    }
    int type = parser_parse_type(tokens[2]);
    int distance = 0;
    int made = 0;
    if (type < 0 || !parser_parse_uint(tokens[3], 0, 99, &distance) ||
        !parser_parse_uint(tokens[4], 0, 1, &made)) {
        return 0;
    }
    memset(out, 0, sizeof(*out));
    strncpy(out->id, tokens[0], APP_MAX_NAME - 1);
    strncpy(out->player, tokens[1], APP_MAX_NAME - 1);
    out->type = type;
    out->distance = distance;
    out->made = made;
    return 1;
}
