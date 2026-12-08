#include "common.h"

bool lex_is_upper_word(const char *text)
{
    if (text == NULL || *text == '\0') {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (*p < 'A' || *p > 'Z') {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *raw, int64_t *out)
{
    if (raw == NULL || *raw == '\0' || strlen(raw) > 9) {
        return false;
    }
    int64_t value = 0;
    for (const char *p = raw; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return false;
        }
        value = value * 10 + (*p - '0');
    }
    if (value > 1000000) {
        return false;
    }
    *out = value;
    return true;
}

const Field *cmd_field(const Command *command, const char *key)
{
    for (int i = 0; i < command->field_count; ++i) {
        if (strcmp(command->fields[i].key, key) == 0) {
            return &command->fields[i];
        }
    }
    return NULL;
}

StatusCode lex_decode(const char *line, Command *command)
{
    char work[MAX_INPUT];
    command->command[0] = '\0';
    command->field_count = 0;
    strncpy(work, line, sizeof(work) - 1);
    work[sizeof(work) - 1] = '\0';
    char *token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        return ST_OK;
    }
    if (strlen(token) >= MAX_COMMAND || !lex_is_upper_word(token)) {
        return ST_SYNTAX;
    }
    strncpy(command->command, token, MAX_COMMAND - 1);
    command->command[MAX_COMMAND - 1] = '\0';
    int tokens = 1;
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        tokens += 1;
        if (tokens > 16) {
            return ST_SYNTAX;
        }
        char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || *(equal + 1) == '\0') {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(equal - token);
        size_t value_len = strlen(equal + 1);
        if (key_len == 0 || key_len >= MAX_KEY || value_len >= MAX_VALUE) {
            return ST_SYNTAX;
        }
        for (size_t i = 0; i < key_len; ++i) {
            if (token[i] < 'a' || token[i] > 'z') {
                return ST_SYNTAX;
            }
        }
        for (int i = 0; i < command->field_count; ++i) {
            if (strncmp(command->fields[i].key, token, key_len) == 0 &&
                command->fields[i].key[key_len] == '\0') {
                return ST_SYNTAX;
            }
        }
        if (command->field_count >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        Field *field = &command->fields[command->field_count++];
        memcpy(field->key, token, key_len);
        field->key[key_len] = '\0';
        strncpy(field->value, equal + 1, MAX_VALUE - 1);
        field->value[MAX_VALUE - 1] = '\0';
    }
    return ST_OK;
}
