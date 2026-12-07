#include "app.h"

int parse_line(const char *line, ParsedLine *out) {
    char text[512];
    char *token;
    int i;
    size_t length = strlen(line);
    out->argc = 0;
    out->command[0] = '\0';
    if (length >= sizeof(text)) {
        length = sizeof(text) - 1;
    }
    memcpy(text, line, length);
    text[length] = '\0';
    token = strtok(text, " \t\r\n");
    if (token == NULL) {
        return 0;
    }
    for (i = 0; token[i] != '\0' && i < 15; i += 1) {
        out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    out->command[i] = '\0';
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        if (out->argc < MAX_TOKENS) {
            for (i = 0; token[i] != '\0' && i < 31; i += 1) {
                out->args[out->argc][i] = token[i];
            }
            out->args[out->argc][i] = '\0';
            out->argc += 1;
        } else {
            out->argc = MAX_TOKENS + 1;
            break;
        }
        token = strtok(NULL, " \t\r\n");
    }
    return out->argc;
}

bool parse_int(const char *token, int low, int high, int *value) {
    int index = 0;
    int sign = 1;
    long long number = 0;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (token[index] == '+' || token[index] == '-') {
        if (token[index] == '-') {
            sign = -1;
        }
        index += 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    while (token[index] != '\0') {
        char digit = token[index];
        if (digit < '0' || digit > '9') {
            return false;
        }
        number = number * 10 + (digit - '0');
        if (number > 1000000) {
            return false;
        }
        index += 1;
    }
    number *= sign;
    if (number < low || number > high) {
        return false;
    }
    *value = (int)number;
    return true;
}

bool parse_single(const ParsedLine *parsed, int low, int high, int *value) {
    if (parsed->argc != 1) {
        return false;
    }
    return parse_int(parsed->args[0], low, high, value);
}

bool parse_pair(const ParsedLine *parsed, int la, int ha, int lb, int hb,
                int *first, int *second) {
    if (parsed->argc != 2) {
        return false;
    }
    if (!parse_int(parsed->args[0], la, ha, first)) {
        return false;
    }
    return parse_int(parsed->args[1], lb, hb, second);
}
