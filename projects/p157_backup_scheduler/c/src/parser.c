#include "app.h"

#define MAX_TOKENS 16

static int is_space_char(char c) {
    return c == ' ' || c == '\t' || c == '\n' ||
           c == '\r' || c == '\v' || c == '\f';
}

void upper_copy(const char *text, char *out, size_t cap) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (text[i] != '\0' && i + 1 < cap) {
        char c = text[i];
        if (c >= 'a' && c <= 'z') {
            c = (char)(c - 'a' + 'A');
        }
        out[i] = c;
        i += 1;
    }
    out[i] = '\0';
}

int parse_line(char *line, char *cmd, size_t cmd_cap, char **args, int *argc) {
    char *p = line;
    char *start;
    while (*p != '\0' && is_space_char(*p)) {
        p += 1;
    }
    if (*p == '\0') {
        return 0;
    }
    start = p;
    while (*p != '\0' && !is_space_char(*p)) {
        p += 1;
    }
    if (*p != '\0') {
        *p = '\0';
        p += 1;
    }
    upper_copy(start, cmd, cmd_cap);
    *argc = 0;
    while (1) {
        while (*p != '\0' && is_space_char(*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        start = p;
        while (*p != '\0' && !is_space_char(*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
        if (*argc < MAX_TOKENS) {
            args[*argc] = start;
        }
        *argc += 1;
    }
    return 1;
}

int parse_int_token(const char *text, int low, int high, int *value, char *err) {
    size_t i = 0;
    int negative = 0;
    int huge = 0;
    long long number = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        i = 1;
    }
    if (text[i] == '\0') {
        strcpy(err, "ERR SYNTAX");
        return 0;
    }
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            strcpy(err, "ERR SYNTAX");
            return 0;
        }
        if (!huge) {
            number = number * 10 + (text[i] - '0');
            if (number > 1000000000LL) {
                huge = 1;
            }
        }
        i += 1;
    }
    if (negative) {
        number = -number;
    }
    if (huge || number < low || number > high) {
        strcpy(err, "ERR RANGE");
        return 0;
    }
    *value = (int)number;
    err[0] = '\0';
    return 1;
}

int parse_enum(const char *text, const char **allowed, int count,
               char *value, size_t cap, char *err) {
    char temp[32];
    upper_copy(text, temp, sizeof(temp));
    for (int i = 0; i < count; i += 1) {
        if (strcmp(temp, allowed[i]) == 0) {
            snprintf(value, cap, "%s", allowed[i]);
            err[0] = '\0';
            return 1;
        }
    }
    strcpy(err, "ERR RANGE");
    return 0;
}

int parse_name(const char *text, char *value, size_t cap, char *err) {
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        strcpy(err, "ERR RANGE");
        return 0;
    }
    snprintf(value, cap, "%s", text);
    err[0] = '\0';
    return 1;
}
