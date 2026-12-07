#include "app.h"

static int known_command(const char *command) {
    static const char *names[] = {
        "INIT", "ADD", "UPDATE", "DEL", "UNDO", "QUERY", "RANK", "STATS", "QUIT"
    };
    size_t index;
    for (index = 0; index < sizeof(names) / sizeof(names[0]); ++index) {
        if (strcmp(command, names[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

int parse_line(char *line, ParsedLine *out, const char **error) {
    char *cursor = line;
    char *token;
    size_t index;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    token = strtok(cursor, " \t\r\n\v\f");
    if (token == NULL || strlen(token) >= MAX_COMMAND) {
        *error = "ERR SYNTAX";
        return -1;
    }
    for (index = 0; token[index] != '\0'; ++index) {
        out->command[index] = (char)toupper((unsigned char)token[index]);
    }
    out->command[index] = '\0';
    if (!known_command(out->command)) {
        *error = "ERR SYNTAX";
        return -1;
    }
    out->argc = 0;
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        if (out->argc >= MAX_ARGS) {
            *error = "ERR SYNTAX";
            return -1;
        }
        out->args[out->argc] = token;
        out->argc += 1;
    }
    return 1;
}

const char *parse_int(const char *token, long long low, long long high, long long *out) {
    size_t start = 0;
    size_t index;
    char *end = NULL;
    long long value;
    if (token == NULL || token[0] == '\0') {
        return "ERR ARG";
    }
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return "ERR ARG";
    }
    for (index = start; token[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)token[index])) {
            return "ERR ARG";
        }
    }
    errno = 0;
    value = strtoll(token, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return "ERR ARG";
    }
    if (value < low || value > high) {
        return "ERR ARG";
    }
    *out = value;
    return NULL;
}

int valid_name(const char *token) {
    size_t length;
    size_t index;
    if (token == NULL) {
        return 0;
    }
    length = strlen(token);
    if (length == 0 || length > MAX_NAME) {
        return 0;
    }
    for (index = 0; index < length; ++index) {
        unsigned char code = (unsigned char)token[index];
        if (code < 33 || code > 126) {
            return 0;
        }
    }
    return 1;
}

static int equals_ci(const char *left, const char *right) {
    size_t index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (tolower((unsigned char)left[index]) !=
                tolower((unsigned char)right[index])) {
            return 0;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

const char *parse_metric(const char *token) {
    if (token == NULL) {
        return NULL;
    }
    if (equals_ci(token, "goals")) {
        return "goals";
    }
    if (equals_ci(token, "assists")) {
        return "assists";
    }
    if (equals_ci(token, "saves")) {
        return "saves";
    }
    if (equals_ci(token, "points")) {
        return "points";
    }
    return NULL;
}
