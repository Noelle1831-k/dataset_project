#include "app.h"

#include <ctype.h>

int parser_tokenize(char *line, char *tokens[], int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

void parser_upper(char *token) {
    if (token == NULL) {
        return;
    }
    int index = 0;
    while (token[index] != '\0') {
        token[index] = (char)toupper((unsigned char)token[index]);
        index += 1;
    }
}

int parser_parse_int(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0) {
        return 0;
    }
    int sign = 1;
    int index = 0;
    if (token[0] == '-' || token[0] == '+') {
        sign = token[0] == '-' ? -1 : 1;
        index = 1;
        if (token[index] == '\0') {
            return 0;
        }
    }
    long long total = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (ch - '0');
        if (total > 1000000000LL) {
            return 0;
        }
        index += 1;
    }
    *value = sign * (int)total;
    return 1;
}

int parser_parse_bounded(const char *token, int low, int high, int *value) {
    int parsed = 0;
    if (!parser_parse_int(token, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parser_known_command(const char *name) {
    return strcmp(name, "INIT") == 0 || strcmp(name, "DEPLOY") == 0 ||
           strcmp(name, "MOVE") == 0 || strcmp(name, "ENGAGE") == 0 ||
           strcmp(name, "UNDO") == 0 || strcmp(name, "QUERY") == 0 ||
           strcmp(name, "QUIT") == 0;
}
