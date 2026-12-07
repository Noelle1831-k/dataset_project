#include "common.h"

static void copy_text(char *target, size_t capacity, const char *source) {
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

static bool valid_sku_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
}

const char *lex_nonnegative(const char *text, int64_t *value) {
    size_t index = 0;
    if (text[0] == '+') {
        index = 1;
    }
    if (text[index] == '\0') {
        return "ERR ARG";
    }
    int64_t result = 0;
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return "ERR ARG";
        }
        int64_t digit = text[index] - '0';
        if (result > (INT64_C(1000000000000000000) - digit) / 10) {
            return "ERR ARG";
        }
        result = result * 10 + digit;
    }
    *value = result;
    return NULL;
}

const char *lex_sku(const char *text, char output[SKU_MAX + 1]) {
    size_t length = strlen(text);
    if (length == 0 || length > SKU_MAX) {
        return "ERR ARG";
    }
    for (size_t index = 0; index < length; ++index) {
        if (!valid_sku_char(text[index])) {
            return "ERR ARG";
        }
    }
    copy_text(output, SKU_MAX + 1, text);
    return NULL;
}

const char *lex_parse_line(const char *line, Command *command) {
    char work[2048];
    memset(command, 0, sizeof(*command));
    copy_text(work, sizeof(work), line);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return NULL;
    }
    copy_text(command->verb, sizeof(command->verb), token);
    for (size_t index = 0; command->verb[index] != '\0'; ++index) {
        command->verb[index] = (char)toupper((unsigned char)command->verb[index]);
    }
    token = strtok(NULL, " \t\r\n");
    if (strcmp(command->verb, "EXIT") == 0 || strcmp(command->verb, "QUIT") == 0) {
        if (token != NULL) {
            return "ERR SYNTAX";
        }
        command->stop = true;
        return NULL;
    }
    while (token != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || command->nfields >= MAX_FIELDS) {
            return "ERR SYNTAX";
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (*key == '\0' || *value == '\0') {
            return "ERR SYNTAX";
        }
        for (int index = 0; index < command->nfields; ++index) {
            if (strcmp(command->fields[index].key, key) == 0) {
                return "ERR SYNTAX";
            }
        }
        Field *field = &command->fields[command->nfields];
        copy_text(field->key, sizeof(field->key), key);
        for (size_t index = 0; field->key[index] != '\0'; ++index) {
            field->key[index] = (char)tolower((unsigned char)field->key[index]);
        }
        copy_text(field->value, sizeof(field->value), value);
        command->nfields += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return NULL;
}

bool lex_has(const Command *command, const char *key) {
    return lex_get(command, key) != NULL;
}

const char *lex_get(const Command *command, const char *key) {
    for (int index = 0; index < command->nfields; ++index) {
        if (strcmp(command->fields[index].key, key) == 0) {
            return command->fields[index].value;
        }
    }
    return NULL;
}

const char *lex_require_keys(const Command *command, const char *const keys[],
                             int count) {
    for (int index = 0; index < command->nfields; ++index) {
        bool allowed = false;
        for (int key_index = 0; key_index < count; ++key_index) {
            if (strcmp(command->fields[index].key, keys[key_index]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return "ERR SYNTAX";
        }
    }
    for (int key_index = 0; key_index < count; ++key_index) {
        if (lex_get(command, keys[key_index]) == NULL) {
            return "ERR SYNTAX";
        }
    }
    return NULL;
}

const char *lex_allow_only(const Command *command, const char *const keys[],
                           int count) {
    for (int index = 0; index < command->nfields; ++index) {
        bool allowed = false;
        for (int key_index = 0; key_index < count; ++key_index) {
            if (strcmp(command->fields[index].key, keys[key_index]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return "ERR SYNTAX";
        }
    }
    return NULL;
}
