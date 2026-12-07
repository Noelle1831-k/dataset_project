#include "app.h"

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int split_tokens(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && is_space_char(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (line[pos] != '\0' && !is_space_char(line[pos])) {
            pos += 1;
        }
        if (count < max_tokens) {
            size_t length = pos - start;
            if (length >= TOKEN_MAX) {
                length = TOKEN_MAX - 1;
            }
            memcpy(tokens[count], line + start, length);
            tokens[count][length] = '\0';
            count += 1;
        }
    }
    return count;
}

bool parse_int(const char *token, int *value) {
    size_t pos = 0;
    int sign = 1;
    if (token[pos] == '+' || token[pos] == '-') {
        if (token[pos] == '-') {
            sign = -1;
        }
        pos += 1;
    }
    if (token[pos] == '\0') {
        return false;
    }
    long long number = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        number = number * 10 + (ch - '0');
        if (number > MAX_ABS_INT) {
            return false;
        }
        pos += 1;
    }
    int result = (int)number * sign;
    if (result < -MAX_ABS_INT || result > MAX_ABS_INT) {
        return false;
    }
    *value = result;
    return true;
}

Command read_command(const char *line) {
    Command command;
    char tokens[ARG_MAX + 1][TOKEN_MAX];
    int count = split_tokens(line, tokens, ARG_MAX + 1);
    command.argc = 0;
    command.empty = count == 0;
    command.name[0] = '\0';
    if (count == 0) {
        return command;
    }
    strcpy(command.name, tokens[0]);
    for (size_t i = 0; command.name[i] != '\0'; ++i) {
        if (command.name[i] >= 'a' && command.name[i] <= 'z') {
            command.name[i] = (char)(command.name[i] - 32);
        }
    }
    command.argc = count - 1;
    if (command.argc > ARG_MAX) {
        command.argc = ARG_MAX;
    }
    for (int i = 0; i < command.argc; ++i) {
        strcpy(command.args[i], tokens[i + 1]);
    }
    return command;
}
