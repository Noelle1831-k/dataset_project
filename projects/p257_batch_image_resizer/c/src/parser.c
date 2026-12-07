#include "app.h"

static void upper_copy(const char *source, char *dest, size_t capacity) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        dest[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    dest[index] = '\0';
}

const char *parse_integer(const char *token, long long *out) {
    size_t index = 0;
    int sign = 1;
    long long value = 0;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (token[index] == '\0') {
        return "BAD_INT";
    }
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return "BAD_INT";
        }
        value = value * 10 + (token[index] - '0');
        if (value > 2000000000LL) {
            return "BAD_INT";
        }
        index += 1;
    }
    *out = value * sign;
    return NULL;
}

const char *parse_id(const char *token, int *out) {
    long long value = 0;
    const char *error = parse_integer(token, &value);
    if (error != NULL) {
        return error;
    }
    if (value < 1 || value > 999999) {
        return "BAD_ID";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_dimension(const char *token, int *out) {
    long long value = 0;
    const char *error = parse_integer(token, &value);
    if (error != NULL) {
        return error;
    }
    if (value < 1 || value > 10000) {
        return "BAD_DIMENSION";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_format(const char *token, char *out) {
    upper_copy(token, out, 8);
    if (strcmp(out, "JPEG") != 0 && strcmp(out, "PNG") != 0 &&
        strcmp(out, "GIF") != 0) {
        return "BAD_FORMAT";
    }
    return NULL;
}

const char *parse_mode(const char *token, char *out) {
    upper_copy(token, out, 12);
    if (strcmp(out, "FIT") != 0 && strcmp(out, "FILL") != 0 &&
        strcmp(out, "STRETCH") != 0) {
        return "BAD_MODE";
    }
    return NULL;
}

const char *parse_algo(const char *token, char *out) {
    upper_copy(token, out, 12);
    if (strcmp(out, "NEAREST") != 0 && strcmp(out, "BILINEAR") != 0 &&
        strcmp(out, "LANCZOS") != 0) {
        return "BAD_ALGO";
    }
    return NULL;
}

static int expected_arity(const char *command) {
    if (strcmp(command, "ADD") == 0) {
        return 6;
    }
    if (strcmp(command, "SET") == 0) {
        return 3;
    }
    if (strcmp(command, "RESIZE") == 0 || strcmp(command, "DEL") == 0 ||
        strcmp(command, "RANK") == 0) {
        return 1;
    }
    if (strcmp(command, "UNDO") == 0 || strcmp(command, "STATS") == 0) {
        return 0;
    }
    if (strcmp(command, "LIST") == 0) {
        return -2;
    }
    if (strcmp(command, "QUIT") == 0) {
        return -1;
    }
    return -3;
}

const char *parse_command(const char *line, ParsedCommand *out) {
    char copy[MAX_LINE];
    char *token = NULL;
    int arity = 0;
    size_t length = strlen(line);
    if (length >= sizeof(copy)) {
        length = sizeof(copy) - 1;
    }
    memcpy(copy, line, length);
    copy[length] = '\0';
    out->argc = 0;
    out->command[0] = '\0';
    token = strtok(copy, " \t\r\n");
    if (token == NULL) {
        return NULL;
    }
    upper_copy(token, out->command, sizeof(out->command));
    arity = expected_arity(out->command);
    if (arity == -3) {
        return "UNKNOWN_COMMAND";
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->argc >= MAX_ARGS || strlen(token) >= MAX_TOKEN) {
            return "ARG_COUNT";
        }
        strcpy(out->argv[out->argc], token);
        out->argc += 1;
    }
    if (arity >= 0 && out->argc != arity) {
        return "ARG_COUNT";
    }
    if (strcmp(out->command, "LIST") == 0 && out->argc > 1) {
        return "ARG_COUNT";
    }
    if (strcmp(out->command, "QUIT") == 0 && out->argc != 0) {
        return "ARG_COUNT";
    }
    return NULL;
}

int is_mutation(const char *command) {
    return strcmp(command, "ADD") == 0 || strcmp(command, "SET") == 0 ||
           strcmp(command, "RESIZE") == 0 || strcmp(command, "DEL") == 0;
}
