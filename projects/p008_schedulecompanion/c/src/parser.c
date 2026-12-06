#include "app.h"

int parse_int(const char *token, int *value) {
    int start = 0;
    int i;
    int parsed = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-' || token[0] == '+') {
        if (token[1] == '\0') {
            return 0;
        }
        start = 1;
    }
    for (i = start; token[i] != '\0'; i++) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
    }
    for (i = start; token[i] != '\0'; i++) {
        parsed = parsed * 10 + (token[i] - '0');
    }
    *value = token[0] == '-' ? -parsed : parsed;
    return 1;
}

int is_status_name(const char *name) {
    return strcmp(name, "plan") == 0 || strcmp(name, "active") == 0 ||
           strcmp(name, "progressing") == 0 || strcmp(name, "done") == 0;
}

int is_field_name(const char *name) {
    return strcmp(name, "title") == 0 || strcmp(name, "priority") == 0 ||
           strcmp(name, "duration") == 0 || strcmp(name, "slot") == 0 ||
           strcmp(name, "progress") == 0;
}

int line_is_blank(const char *line) {
    int i;
    for (i = 0; line[i] != '\0'; i++) {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\r' && line[i] != '\n') {
            return 0;
        }
    }
    return 1;
}

int split_tokens(const char *line, TokenList *out) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        int length = 0;
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor++;
        }
        if (*cursor == '\0' || count >= MAX_TOKENS) {
            break;
        }
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            if (length < TITLE_LEN - 1) {
                out->tokens[count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        out->tokens[count][length] = '\0';
        count++;
    }
    out->count = count;
    return count;
}
