#include "app.h"

void parse_line(char *line, char *command, char **args, int *argc) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    command[0] = '\0';
    if (token == NULL) {
        *argc = 0;
        return;
    }
    size_t index = 0;
    while (token[index] != '\0' && index + 1 < KEY_LEN) {
        command[index] = (char)toupper((unsigned char)token[index]);
        index += 1;
    }
    command[index] = '\0';
    token = strtok(NULL, " \t\r\n");
    while (token != NULL && count < MAX_TOKENS) {
        args[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    *argc = count;
}

int parse_long(const char *text, long *value) {
    char *end = NULL;
    errno = 0;
    long parsed = strtol(text, &end, 10);
    if (text[0] == '\0' || end == NULL || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_key(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 32) {
        return 0;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        int letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    return 1;
}

const char *score_arg(const char *text, int *value) {
    long parsed = 0;
    if (!parse_long(text, &parsed)) {
        return "ERR BAD_INT";
    }
    if (parsed < 0 || parsed > 1000) {
        return "ERR RANGE";
    }
    *value = (int)parsed;
    return NULL;
}

void text_arg(char **args, int count, int start, char *out, size_t cap) {
    if (start >= count) {
        snprintf(out, cap, "-");
        return;
    }
    out[0] = '\0';
    for (int i = start; i < count; ++i) {
        if (i > start) {
            strncat(out, " ", cap - strlen(out) - 1);
        }
        strncat(out, args[i], cap - strlen(out) - 1);
    }
}
