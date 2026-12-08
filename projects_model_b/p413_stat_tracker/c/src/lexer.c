#include "common.h"

static bool lex_text_ok(const char *raw, size_t maximum)
{
    size_t length;
    size_t index;

    if (raw == NULL) {
        return false;
    }
    length = strlen(raw);
    if (length == 0 || length > maximum) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)raw[index];
        if (!isalnum(ch) && raw[index] != '_' && raw[index] != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse(const char *line, ParsedLine *parsed)
{
    size_t index = 0;
    size_t length = strlen(line);

    memset(parsed, 0, sizeof(*parsed));
    while (index < length && isspace((unsigned char)line[index])) {
        ++index;
    }
    if (index >= length) {
        return ST_OK;
    }
    {
        size_t start = index;
        size_t command_length;
        size_t offset;
        while (index < length && !isspace((unsigned char)line[index])) {
            ++index;
        }
        command_length = index - start;
        if (command_length == 0 || command_length > 15) {
            return ST_BAD_ARG;
        }
        for (offset = 0; offset < command_length; ++offset) {
            parsed->command[offset] = (char)toupper((unsigned char)line[start + offset]);
        }
        parsed->command[command_length] = '\0';
    }
    while (index < length) {
        size_t start;
        size_t equals;
        size_t key_length;
        size_t value_length;
        int arg_index;
        while (index < length && isspace((unsigned char)line[index])) {
            ++index;
        }
        if (index >= length) {
            break;
        }
        start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            ++index;
        }
        equals = start;
        while (equals < index && line[equals] != '=') {
            ++equals;
        }
        if (equals >= index || equals == start || equals + 1 >= index) {
            return ST_BAD_ARG;
        }
        key_length = equals - start;
        value_length = index - equals - 1;
        if (key_length >= MAX_KEY || value_length >= MAX_VALUE) {
            return ST_BAD_ARG;
        }
        if (parsed->arg_count >= MAX_ARGS) {
            return ST_BAD_ARG;
        }
        for (arg_index = 0; arg_index < parsed->arg_count; ++arg_index) {
            if (strncmp(parsed->args[arg_index].key, line + start, key_length) == 0 &&
                parsed->args[arg_index].key[key_length] == '\0') {
                return ST_BAD_ARG;
            }
        }
        {
            size_t offset;
            for (offset = 0; offset < key_length; ++offset) {
                if (isupper((unsigned char)line[start + offset])) {
                    return ST_BAD_ARG;
                }
            }
            memcpy(parsed->args[parsed->arg_count].key, line + start, key_length);
            parsed->args[parsed->arg_count].key[key_length] = '\0';
            memcpy(parsed->args[parsed->arg_count].value, line + equals + 1,
                   value_length);
            parsed->args[parsed->arg_count].value[value_length] = '\0';
            parsed->arg_count += 1;
        }
    }
    return ST_OK;
}

bool lex_has(const ParsedLine *parsed, const char *key)
{
    int index;
    for (index = 0; index < parsed->arg_count; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const ParsedLine *parsed, const char *key)
{
    int index;
    for (index = 0; index < parsed->arg_count; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return parsed->args[index].value;
        }
    }
    return NULL;
}

StatusCode lex_uint(const char *raw, int64_t limit, int64_t *value)
{
    int64_t result = 0;
    size_t index;
    size_t length;

    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    length = strlen(raw);
    for (index = 0; index < length; ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return ST_BAD_ARG;
        }
        result = result * 10 + (int64_t)(raw[index] - '0');
        if (result > limit) {
            return ST_BAD_ARG;
        }
    }
    *value = result;
    return ST_OK;
}

StatusCode lex_validate_id(const char *raw, char *out)
{
    if (!lex_text_ok(raw, ID_CAP - 1)) {
        return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_validate_name(const char *raw, char *out)
{
    if (!lex_text_ok(raw, NAME_CAP - 1)) {
        return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_validate_sport(const char *raw, char *out)
{
    if (raw == NULL || !dom_valid_sport(raw)) {
        return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_validate_role(const char *raw, char *out)
{
    if (raw == NULL || !dom_valid_role(raw)) {
        return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_check_keys(const ParsedLine *parsed, const char **allowed, int count)
{
    int arg_index;
    int allowed_index;
    for (arg_index = 0; arg_index < parsed->arg_count; ++arg_index) {
        bool found = false;
        for (allowed_index = 0; allowed_index < count; ++allowed_index) {
            if (strcmp(parsed->args[arg_index].key, allowed[allowed_index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
