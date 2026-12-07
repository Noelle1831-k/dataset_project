#include "app.h"

int split_line(const char *line, char tokens[][MAX_WORD], int max_tokens) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && isspace((unsigned char)line[i])) {
            i += 1;
        }
        if (line[i] == '\0' || count >= max_tokens) {
            break;
        }
        size_t length = 0;
        while (line[i] != '\0' && !isspace((unsigned char)line[i])) {
            if (length < MAX_WORD - 1) {
                tokens[count][length] = line[i];
                length += 1;
            }
            i += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

bool parse_integer(const char *text, long long *out) {
    size_t i = 0;
    int sign = 1;
    if (text[i] == '+' || text[i] == '-') {
        if (text[i] == '-') {
            sign = -1;
        }
        i += 1;
    }
    if (text[i] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        int digit = text[i] - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
        i += 1;
    }
    *out = sign < 0 ? -value : value;
    return true;
}

bool parse_id(const char *text, int *out) {
    long long value = 0;
    if (!parse_integer(text, &value) || value <= 0 || value > MAX_ID) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_score(const char *text, int *out) {
    if (strcmp(text, "_") == 0) {
        *out = -1;
        return true;
    }
    long long value = 0;
    if (!parse_integer(text, &value) || value < 0 || value > MAX_SCORE) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool validate_text(const char *text, char *out) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_TOKEN) {
        return false;
    }
    memcpy(out, text, length + 1);
    return true;
}

bool valid_field(const char *field) {
    return strcmp(field, "name") == 0 || strcmp(field, "score") == 0 ||
        strcmp(field, "city") == 0;
}

void parse_command(char tokens[][MAX_WORD], int count, ParsedCommand *parsed) {
    parsed->valid = false;
    parsed->argc = 0;
    parsed->command[0] = '\0';
    if (count <= 0) {
        return;
    }
    char command[16];
    size_t length = strlen(tokens[0]);
    if (length >= sizeof(command)) {
        return;
    }
    for (size_t i = 0; i < length; i += 1) {
        command[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    command[length] = '\0';
    int wanted = 1;
    bool known = true;
    if (strcmp(command, "CREATE") == 0) {
        wanted = 5;
    } else if (strcmp(command, "UPDATE") == 0 || strcmp(command, "QUERY") == 0) {
        wanted = 4;
    } else if (strcmp(command, "DELETE") == 0 || strcmp(command, "RANK") == 0) {
        wanted = 2;
    } else if (strcmp(command, "UNDO") != 0 && strcmp(command, "PROFILE") != 0 &&
        strcmp(command, "QUIT") != 0) {
        known = false;
    }
    if (!known || count != wanted) {
        return;
    }
    memcpy(parsed->command, command, length + 1);
    parsed->valid = true;
    parsed->argc = count - 1;
    for (int i = 1; i < count; i += 1) {
        size_t arg_len = strlen(tokens[i]);
        if (arg_len >= MAX_WORD) {
            parsed->valid = false;
            return;
        }
        memcpy(parsed->args[i - 1], tokens[i], arg_len + 1);
    }
}
