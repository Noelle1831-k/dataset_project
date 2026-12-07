#include "common.h"

bool lex_is_blank(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse(const char *line, Command *command) {
    char work[TM_MAX_LINE + 1];
    memset(command, 0, sizeof(*command));
    strncpy(work, line, TM_MAX_LINE);
    work[TM_MAX_LINE] = '\0';
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_SYNTAX;
    }
    if (strlen(token) >= TM_NAME_CAP) {
        return ST_SYNTAX;
    }
    strcpy(command->name, token);
    lex_upper(command->name);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (command->count >= TM_MAX_FIELDS) {
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        if (strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (strlen(key) >= TM_KEY_CAP || strlen(value) >= TM_VALUE_CAP) {
            return ST_SYNTAX;
        }
        strcpy(command->fields[command->count].key, key);
        lex_lower(command->fields[command->count].key);
        strcpy(command->fields[command->count].value, value);
        for (int index = 0; index < command->count; ++index) {
            if (strcmp(command->fields[index].key,
                       command->fields[command->count].key) == 0) {
                return ST_SYNTAX;
            }
        }
        command->count += 1;
    }
    return ST_OK;
}

const char *cmd_get(const Command *command, const char *key) {
    for (int index = 0; index < command->count; ++index) {
        if (strcmp(command->fields[index].key, key) == 0) {
            return command->fields[index].value;
        }
    }
    return NULL;
}

bool cmd_has(const Command *command, const char *key) {
    return cmd_get(command, key) != NULL;
}

bool lex_only(const Command *command, const char *const allowed[], size_t count) {
    for (int index = 0; index < command->count; ++index) {
        bool accepted = false;
        for (size_t item = 0; item < count; ++item) {
            if (strcmp(command->fields[index].key, allowed[item]) == 0) {
                accepted = true;
                break;
            }
        }
        if (!accepted) {
            return false;
        }
    }
    return true;
}

bool lex_require(const Command *command, const char *const required[], size_t count) {
    for (size_t item = 0; item < count; ++item) {
        if (!cmd_has(command, required[item])) {
            return false;
        }
    }
    return true;
}

bool lex_int(const char *text, int64_t *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        cursor += 1;
    }
    if (*cursor == '\0' || strlen(cursor) > 9) {
        return false;
    }
    int64_t parsed = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        parsed = parsed * 10 + (*cursor - '0');
        cursor += 1;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        const char character = text[index];
        if (!isalnum((unsigned char)character) && character != '_' &&
            character != '-') {
            return false;
        }
    }
    return true;
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

void lex_lower(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}

void io_add(Output *output, const char *line) {
    if (output->count >= TM_MAX_OUT_LINES) {
        return;
    }
    strncpy(output->lines[output->count], line, TM_MAX_OUT_TEXT - 1);
    output->lines[output->count][TM_MAX_OUT_TEXT - 1] = '\0';
    output->count += 1;
}
