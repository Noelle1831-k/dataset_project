#include "common.h"

const char *lex_status_code(StatusCode status) {
    if (status == ST_SYNTAX) return "SYNTAX";
    if (status == ST_BAD_ARG) return "ARG";
    if (status == ST_CONFLICT) return "CONFLICT";
    if (status == ST_NOT_FOUND) return "NOT_FOUND";
    if (status == ST_EMPTY) return "EMPTY";
    return "OK";
}

static bool known_command(const char *name) {
    static const char *commands[] = {
        "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
        "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"
    };
    size_t index = 0;
    for (index = 0; index < sizeof(commands) / sizeof(commands[0]); ++index) {
        if (strcmp(name, commands[index]) == 0) return true;
    }
    return false;
}

static bool allowed_field(const char *command, const char *key) {
    if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "title") == 0
            || strcmp(key, "category") == 0 || strcmp(key, "level") == 0
            || strcmp(key, "minutes") == 0 || strcmp(key, "rating") == 0
            || strcmp(key, "format") == 0;
    }
    if (strcmp(command, "REMOVE") == 0) return strcmp(key, "id") == 0;
    if (strcmp(command, "ROLLBACK") == 0) return strcmp(key, "steps") == 0;
    if (strcmp(command, "FILTER") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "category") == 0
            || strcmp(key, "level") == 0 || strcmp(key, "max_minutes") == 0
            || strcmp(key, "min_rating") == 0 || strcmp(key, "format") == 0;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return strcmp(key, "top") == 0 || strcmp(key, "category") == 0;
    }
    return false;
}

static bool duplicate_key(const Command *command, const char *key) {
    int index = 0;
    for (index = 0; index < command->field_count; ++index) {
        if (strcmp(command->fields[index].key, key) == 0) return true;
    }
    return false;
}

StatusCode lex_tokenize(const char *line, Command *out) {
    char work[QL_INPUT];
    char *token = NULL;
    if (strlen(line) >= sizeof(work)) return ST_SYNTAX;
    strcpy(work, line);
    out->field_count = 0;
    token = strtok(work, " \t\r\n");
    if (token == NULL) return ST_SYNTAX;
    if (strlen(token) >= sizeof(out->name)) return ST_SYNTAX;
    strcpy(out->name, token);
    for (size_t index = 0; out->name[index] != '\0'; ++index) {
        out->name[index] = (char)toupper((unsigned char)out->name[index]);
    }
    if (!known_command(out->name)) return ST_SYNTAX;
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *split = strchr(token, '=');
        char key[QL_MAX_KEY];
        char value[QL_MAX_VALUE];
        size_t key_len = 0;
        size_t value_len = 0;
        if (split == NULL || split == token || split[1] == '\0'
            || strchr(split + 1, '=') != NULL) return ST_SYNTAX;
        key_len = (size_t)(split - token);
        value_len = strlen(split + 1);
        if (key_len == 0 || key_len >= sizeof(key)
            || value_len == 0 || value_len >= sizeof(value)) return ST_BAD_ARG;
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        strcpy(value, split + 1);
        if (duplicate_key(out, key)) return ST_SYNTAX;
        if (!allowed_field(out->name, key)) return ST_BAD_ARG;
        if (out->field_count >= QL_MAX_FIELDS) return ST_BAD_ARG;
        strcpy(out->fields[out->field_count].key, key);
        strcpy(out->fields[out->field_count].value, value);
        out->field_count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

bool lex_has(const Command *command, const char *key) {
    int index = 0;
    for (index = 0; index < command->field_count; ++index) {
        if (strcmp(command->fields[index].key, key) == 0) return true;
    }
    return false;
}

const char *lex_value(const Command *command, const char *key) {
    int index = 0;
    for (index = 0; index < command->field_count; ++index) {
        if (strcmp(command->fields[index].key, key) == 0) {
            return command->fields[index].value;
        }
    }
    return NULL;
}

StatusCode lex_name(const Command *command, const char *key, size_t limit,
                    bool required, char *out) {
    const char *value = lex_value(command, key);
    size_t index = 0;
    out[0] = '\0';
    if (value == NULL) return required ? ST_BAD_ARG : ST_OK;
    if (strlen(value) == 0 || strlen(value) > limit) return ST_BAD_ARG;
    for (index = 0; value[index] != '\0'; ++index) {
        char character = value[index];
        bool allowed = (character >= 'a' && character <= 'z')
            || (character >= 'A' && character <= 'Z')
            || (character >= '0' && character <= '9')
            || character == '_' || character == '-';
        if (!allowed) return ST_BAD_ARG;
    }
    strcpy(out, value);
    return ST_OK;
}

StatusCode lex_int(const Command *command, const char *key, int low, int high,
                   bool required, int fallback, int *out) {
    const char *value = lex_value(command, key);
    int64_t number = 0;
    size_t index = 0;
    *out = fallback;
    if (value == NULL) return required ? ST_BAD_ARG : ST_OK;
    if (value[0] == '\0') return ST_BAD_ARG;
    for (index = 0; value[index] != '\0'; ++index) {
        if (value[index] < '0' || value[index] > '9') return ST_BAD_ARG;
        number = number * 10 + (value[index] - '0');
        if (number > (int64_t)high) return ST_BAD_ARG;
    }
    if (number < (int64_t)low) return ST_BAD_ARG;
    *out = (int)number;
    return ST_OK;
}
