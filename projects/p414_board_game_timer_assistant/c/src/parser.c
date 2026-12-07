#include "app.h"

static bool next_token(const char *line, size_t *cursor, char *buffer, size_t cap) {
    size_t pos = *cursor;
    while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
        pos += 1;
    }
    if (line[pos] == '\0') {
        *cursor = pos;
        return false;
    }
    size_t count = 0;
    while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
        if (count + 1 < cap) {
            buffer[count] = line[pos];
        }
        count += 1;
        pos += 1;
    }
    if (count >= cap) {
        count = cap - 1;
    }
    buffer[count] = '\0';
    *cursor = pos;
    return true;
}

bool parse_integer(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    char *end = NULL;
    errno = 0;
    long long parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return false;
    }
    *value = parsed;
    return true;
}

bool in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool valid_player_id(long long value, int count) {
    return value >= 1 && value <= count;
}

bool valid_name(const char *text) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        int code = (int)(unsigned char)text[index];
        bool lower = code >= 97 && code <= 122;
        bool upper = code >= 65 && code <= 90;
        bool digit = code >= 48 && code <= 57;
        if (!lower && !upper && !digit && code != 95 && code != 45) {
            return false;
        }
    }
    return true;
}

bool parse_command(const char *line, ParsedCommand *command) {
    memset(command, 0, sizeof(*command));
    size_t cursor = 0;
    if (!next_token(line, &cursor, command->command, sizeof(command->command))) {
        return false;
    }
    command->valid = true;
    for (size_t index = 0; command->command[index] != '\0'; index += 1) {
        char ch = command->command[index];
        if (ch >= 'a' && ch <= 'z') {
            command->command[index] = (char)(ch - 32);
        }
    }
    while (true) {
        char token[TOKEN_MAX];
        if (!next_token(line, &cursor, token, sizeof(token))) {
            break;
        }
        if (command->argc >= MAX_ARGS) {
            command->argc = MAX_ARGS + 1;
            break;
        }
        snprintf(command->args[command->argc], TOKEN_MAX, "%s", token);
        command->argc += 1;
    }
    return true;
}
