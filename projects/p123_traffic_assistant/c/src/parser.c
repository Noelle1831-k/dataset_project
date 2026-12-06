#include "app.h"

static const char *ID_CHARS =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";

int valid_id(const char *token) {
    size_t length;
    size_t index;
    if (token == NULL) {
        return 0;
    }
    length = strlen(token);
    if (length == 0 || length > MAX_ID) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        if (strchr(ID_CHARS, token[index]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int parse_integer(const char *token, long long *value) {
    size_t start = 0;
    size_t index;
    int sign = 1;
    long long result = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    for (index = start; token[index] != '\0'; index += 1) {
        char ch = token[index];
        int digit;
        if (ch < '0' || ch > '9') {
            return 0;
        }
        digit = ch - '0';
        if (result > (LLONG_MAX - digit) / 10) {
            return 0;
        }
        result = result * 10 + digit;
    }
    *value = sign * result;
    return 1;
}

int exact_args(int argc, int count) {
    return argc == count;
}

int parse_command(char *line, char *command, char **args, int *argc) {
    char *token = NULL;
    int count = 0;
    token = strtok(line, " \t\r\n");
    if (token == NULL) {
        return 0;
    }
    strncpy(command, token, 15);
    command[15] = '\0';
    for (token = command; token[0] != '\0'; token += 1) {
        if (token[0] >= 'a' && token[0] <= 'z') {
            token[0] = token[0] - 'a' + 'A';
        }
    }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        if (count < MAX_ARGS) {
            args[count] = token;
        }
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    *argc = count;
    return 1;
}

void output_clear(Output *out) {
    out->count = 0;
}

void output_add(Output *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    strncpy(out->lines[out->count], text, MAX_OUT_LEN - 1);
    out->lines[out->count][MAX_OUT_LEN - 1] = '\0';
    out->count += 1;
}

void output_format(Output *out, const char *format, ...) {
    char buffer[MAX_OUT_LEN];
    va_list values;
    va_start(values, format);
    vsnprintf(buffer, sizeof(buffer), format, values);
    va_end(values);
    output_add(out, buffer);
}
