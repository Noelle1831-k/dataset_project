#include "common.h"

int lex_tokenize(char *line, char **tokens, int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= capacity) {
            return -1;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

void lex_upper(char *text) {
    while (*text != '\0') {
        *text = (char)toupper((unsigned char)*text);
        text++;
    }
}

bool lex_parse_id(const char *text, char *output, size_t capacity) {
    size_t length;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length == 0 || length >= capacity || length > 24) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    memcpy(output, text, length + 1);
    return true;
}

bool lex_parse_category(const char *text, char *output, size_t capacity) {
    size_t length;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length == 0 || length >= capacity || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    memcpy(output, text, length + 1);
    return true;
}

bool lex_parse_i64(const char *text, i64 maximum, i64 *output) {
    i64 value = 0;
    if (text == NULL || *text == '\0') {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        i64 digit;
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        digit = (i64)(*cursor - '0');
        if (value > (maximum - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    *output = value;
    return true;
}

bool lex_parse_args(char **tokens, int count, const char **allowed,
                    int allowed_count, ArgMap *output) {
    output->count = 0;
    for (int index = 0; index < count; index++) {
        char *token = tokens[index];
        char *equals = strchr(token, '=');
        bool known = false;
        if (equals == NULL || equals == token || strchr(equals + 1, '=') != NULL) {
            return false;
        }
        *equals = '\0';
        for (int slot = 0; slot < allowed_count; slot++) {
            if (strcmp(token, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return false;
        }
        for (int slot = 0; slot < output->count; slot++) {
            if (strcmp(output->entries[slot].key, token) == 0) {
                return false;
            }
        }
        if (output->count >= ARG_CAP) {
            return false;
        }
        output->entries[output->count].key = token;
        output->entries[output->count].value = equals + 1;
        output->count++;
    }
    return true;
}

const char *arg_get(const ArgMap *args, const char *key) {
    for (int index = 0; index < args->count; index++) {
        if (strcmp(args->entries[index].key, key) == 0) {
            return args->entries[index].value;
        }
    }
    return NULL;
}

bool arg_has(const ArgMap *args, const char *key) {
    return arg_get(args, key) != NULL;
}
