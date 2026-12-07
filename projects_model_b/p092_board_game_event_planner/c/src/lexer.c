#include "common.h"

const char *status_code(StatusCode status)
{
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_SYNTAX:
        return "BAD_SYNTAX";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_UNKNOWN_COMMAND:
        return "UNKNOWN_COMMAND";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_DUPLICATE:
        return "DUPLICATE";
    case ST_CAPACITY:
        return "CAPACITY";
    case ST_DUPLICATE_PLAYER:
        return "DUPLICATE_PLAYER";
    case ST_PLAYER_RANGE:
        return "PLAYER_RANGE";
    case ST_DURATION:
        return "DURATION";
    case ST_GAME_PLANNED:
        return "GAME_PLANNED";
    case ST_MISSING_ATTENDEE:
        return "MISSING_ATTENDEE";
    case ST_NO_PLAN:
        return "NO_PLAN";
    case ST_LIMIT:
        return "LIMIT";
    }
    return "BAD_ARG";
}

StatusCode lex_split(const char *line, LexTokens *tokens)
{
    size_t index = 0;
    tokens->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        size_t length = 0;
        while (line[index + length] != '\0' &&
               !isspace((unsigned char)line[index + length])) {
            length += 1;
        }
        if (tokens->count >= LEX_MAX_TOKENS ||
            length >= LEX_TOKEN_CAP) {
            return ST_BAD_ARG;
        }
        memcpy(tokens->items[tokens->count], line + index, length);
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
        index += length;
    }
    return ST_OK;
}

StatusCode lex_decode(const LexTokens *tokens, LexCommand *command)
{
    if (tokens->count == 0 || strlen(tokens->items[0]) >= LEX_CMD_CAP) {
        return ST_BAD_SYNTAX;
    }
    snprintf(command->name, sizeof(command->name), "%s", tokens->items[0]);
    for (size_t index = 0; command->name[index] != '\0'; index += 1) {
        command->name[index] =
            (char)toupper((unsigned char)command->name[index]);
    }
    command->field_count = 0;
    if (strcmp(command->name, "EXIT") == 0 ||
        strcmp(command->name, "QUIT") == 0) {
        return tokens->count == 1 ? ST_OK : ST_BAD_ARG;
    }
    for (int index = 1; index < tokens->count; index += 1) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_BAD_SYNTAX;
        }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length == 0 || key_length >= LEX_KEY_CAP ||
            value_length >= LEX_TOKEN_CAP ||
            command->field_count >= LEX_MAX_FIELDS) {
            return ST_BAD_SYNTAX;
        }
        for (int prior = 0; prior < command->field_count; prior += 1) {
            if (strlen(command->keys[prior]) == key_length &&
                strncmp(command->keys[prior], token, key_length) == 0) {
                return ST_BAD_SYNTAX;
            }
        }
        memcpy(command->keys[command->field_count], token, key_length);
        command->keys[command->field_count][key_length] = '\0';
        snprintf(command->values[command->field_count],
                 sizeof(command->values[command->field_count]), "%s",
                 equals + 1);
        for (size_t pos = 0;
             command->keys[command->field_count][pos] != '\0'; pos += 1) {
            command->keys[command->field_count][pos] =
                (char)tolower((unsigned char)
                                  command->keys[command->field_count][pos]);
        }
        command->field_count += 1;
    }
    return ST_OK;
}

const char *lex_value(const LexCommand *command, const char *key)
{
    for (int index = 0; index < command->field_count; index += 1) {
        if (strcmp(command->keys[index], key) == 0) {
            return command->values[index];
        }
    }
    return NULL;
}

StatusCode lex_require_fields(const LexCommand *command,
                              const char *const required[], int required_count,
                              const char *const optional[], int optional_count)
{
    for (int index = 0; index < command->field_count; index += 1) {
        bool allowed = false;
        for (int pos = 0; pos < required_count; pos += 1) {
            if (strcmp(command->keys[index], required[pos]) == 0) {
                allowed = true;
            }
        }
        for (int pos = 0; pos < optional_count; pos += 1) {
            if (strcmp(command->keys[index], optional[pos]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    for (int pos = 0; pos < required_count; pos += 1) {
        if (lex_value(command, required[pos]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *out)
{
    if (token == NULL || token[0] == '\0') {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    bool negative = false;
    if (token[index] == '+' || token[index] == '-') {
        negative = token[index] == '-';
        index += 1;
    }
    if (token[index] == '\0') {
        return ST_BAD_ARG;
    }
    unsigned long long value = 0;
    for (; token[index] != '\0'; index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return ST_BAD_ARG;
        }
        unsigned digit = (unsigned)(token[index] - '0');
        if (value > (ULLONG_MAX - digit) / 10ULL) {
            return ST_BAD_ARG;
        }
        value = value * 10ULL + digit;
    }
    int64_t signed_value;
    if (negative) {
        if (value > (unsigned long long)INT64_MAX + 1ULL) {
            return ST_BAD_ARG;
        }
        if (value == (unsigned long long)INT64_MAX + 1ULL) {
            signed_value = INT64_MIN;
        } else {
            signed_value = -(int64_t)value;
        }
    } else {
        if (value > (unsigned long long)INT64_MAX) {
            return ST_BAD_ARG;
        }
        signed_value = (int64_t)value;
    }
    if (signed_value < low || signed_value > high) {
        return ST_BAD_ARG;
    }
    *out = signed_value;
    return ST_OK;
}

StatusCode lex_word(const char *token, char out[WORD_CAP])
{
    if (token == NULL) {
        return ST_BAD_ARG;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 32) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool alpha = (ch >= 'A' && ch <= 'Z') ||
                     (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, WORD_CAP, "%s", token);
    return ST_OK;
}
