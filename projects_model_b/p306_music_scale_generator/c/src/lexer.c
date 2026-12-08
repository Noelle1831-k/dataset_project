#include "common.h"

bool lex_blank(const char *line) {
    for (const char *cursor = line; *cursor != '\0'; cursor++) {
        if (!isspace((unsigned char)*cursor)) {
            return false;
        }
    }
    return true;
}

const char *lex_get(const ParsedLine *parsed, const char *key) {
    for (int index = 0; index < parsed->param_count; index++) {
        if (strcmp(parsed->params[index].key, key) == 0) {
            return parsed->params[index].value;
        }
    }
    return NULL;
}

static bool copy_token(char *output, size_t capacity, const char *source) {
    size_t length = strlen(source);
    if (length == 0 || length >= capacity) {
        return false;
    }
    memcpy(output, source, length + 1);
    return true;
}

StatusCode lex_parse(char *line, ParsedLine *parsed) {
    char *save = NULL;
    char *token = strtok_r(line, " \t\r\n\v\f", &save);
    if (token == NULL) {
        return ST_EMPTY;
    }
    parsed->param_count = 0;
    if (strchr(token, '=') != NULL || !copy_token(parsed->command, sizeof(parsed->command), token)) {
        return ST_SYNTAX;
    }
    for (char *cursor = parsed->command; *cursor != '\0'; cursor++) {
        *cursor = (char)toupper((unsigned char)*cursor);
    }
    while ((token = strtok_r(NULL, " \t\r\n\v\f", &save)) != NULL) {
        if (parsed->param_count >= MAX_PARAMS) {
            return ST_SYNTAX;
        }
        char *separator = strchr(token, '=');
        if (separator == NULL || separator == token || separator[1] == '\0') {
            return ST_SYNTAX;
        }
        *separator = '\0';
        Param *param = &parsed->params[parsed->param_count];
        if (!copy_token(param->key, sizeof(param->key), token) ||
            !copy_token(param->value, sizeof(param->value), separator + 1)) {
            return ST_SYNTAX;
        }
        for (char *key = param->key; *key != '\0'; key++) {
            *key = (char)tolower((unsigned char)*key);
        }
        if (lex_get(parsed, param->key) != NULL) {
            return ST_SYNTAX;
        }
        parsed->param_count++;
    }
    return ST_OK;
}

StatusCode lex_require_keys(const ParsedLine *parsed, const char *const *allowed, int allowed_count,
                            const char *const *required, int required_count) {
    for (int index = 0; index < parsed->param_count; index++) {
        bool known = false;
        for (int slot = 0; slot < allowed_count; slot++) {
            if (strcmp(parsed->params[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < required_count; index++) {
        if (lex_get(parsed, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_text_arg(const ParsedLine *parsed, const char *key, const char **value) {
    const char *found = lex_get(parsed, key);
    if (found == NULL || found[0] == '\0') {
        return ST_BAD_ARG;
    }
    *value = found;
    return ST_OK;
}

StatusCode lex_lower_arg(const ParsedLine *parsed, const char *key, char *output, size_t capacity) {
    const char *value = NULL;
    StatusCode status = lex_text_arg(parsed, key, &value);
    if (status != ST_OK) {
        return status;
    }
    if (strlen(value) >= capacity) {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    for (; value[index] != '\0'; index++) {
        if ((unsigned char)value[index] > 127) {
            return ST_BAD_ARG;
        }
        output[index] = (char)tolower((unsigned char)value[index]);
    }
    output[index] = '\0';
    return ST_OK;
}

StatusCode lex_id_arg(const ParsedLine *parsed, const char *key, char *output, size_t capacity) {
    const char *value = NULL;
    StatusCode status = lex_text_arg(parsed, key, &value);
    if (status != ST_OK || strlen(value) > MAX_ID || strlen(value) >= capacity) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; value[index] != '\0'; index++) {
        char ch = value[index];
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                     (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return ST_BAD_ARG;
        }
    }
    return copy_token(output, capacity, value) ? ST_OK : ST_BAD_ARG;
}

static bool valid_integer(const char *token) {
    size_t index = token[0] == '-' ? 1 : 0;
    if (token[index] == '\0') {
        return false;
    }
    for (; token[index] != '\0'; index++) {
        if (token[index] < '0' || token[index] > '9') {
            return false;
        }
    }
    return true;
}

StatusCode lex_int_arg(const ParsedLine *parsed, const char *key, int *value) {
    const char *token = NULL;
    StatusCode status = lex_text_arg(parsed, key, &token);
    if (status != ST_OK || !valid_integer(token)) {
        return ST_BAD_ARG;
    }
    errno = 0;
    long long parsed_value = strtoll(token, NULL, 10);
    if (errno == ERANGE || parsed_value < INT_MIN || parsed_value > INT_MAX) {
        return ST_RANGE;
    }
    *value = (int)parsed_value;
    return ST_OK;
}

StatusCode lex_int_arg_or(const ParsedLine *parsed, const char *key, int fallback, int *value) {
    if (lex_get(parsed, key) == NULL) {
        *value = fallback;
        return ST_OK;
    }
    return lex_int_arg(parsed, key, value);
}

static StatusCode enforce_range(int value, int minimum, int maximum, int *output) {
    if (value < minimum || value > maximum) {
        return ST_RANGE;
    }
    *output = value;
    return ST_OK;
}

StatusCode lex_bounded_int(const ParsedLine *parsed, const char *key, int minimum, int maximum,
                           int *value) {
    int decoded = 0;
    StatusCode status = lex_int_arg(parsed, key, &decoded);
    return status == ST_OK ? enforce_range(decoded, minimum, maximum, value) : status;
}

StatusCode lex_bounded_int_or(const ParsedLine *parsed, const char *key, int minimum, int maximum,
                              int fallback, int *value) {
    int decoded = 0;
    StatusCode status = lex_int_arg_or(parsed, key, fallback, &decoded);
    return status == ST_OK ? enforce_range(decoded, minimum, maximum, value) : status;
}
