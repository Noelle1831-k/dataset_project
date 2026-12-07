#include "common.h"

static bool is_space_char(char ch) {
    return isspace((unsigned char)ch) != 0;
}

StatusCode lex_trim(const char *source, char *target, size_t capacity) {
    size_t begin = 0;
    size_t end = strlen(source);
    while (begin < end && is_space_char(source[begin])) {
        begin++;
    }
    while (end > begin && is_space_char(source[end - 1])) {
        end--;
    }
    if (end - begin >= capacity) {
        return ST_SYNTAX;
    }
    memcpy(target, source + begin, end - begin);
    target[end - begin] = '\0';
    return ST_OK;
}

StatusCode lex_tokenize(const char *line, TokenList *tokens) {
    size_t position = 0;
    tokens->count = 0;
    while (line[position] != '\0') {
        while (line[position] != '\0' && is_space_char(line[position])) {
            position++;
        }
        if (line[position] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        size_t length = 0;
        while (line[position] != '\0' && !is_space_char(line[position])) {
            if (length + 1 >= TOKEN_LEN) {
                return ST_SYNTAX;
            }
            tokens->items[tokens->count][length++] = line[position++];
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count++;
    }
    if (tokens->count == 0) {
        return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_decode(const TokenList *tokens, FieldMap *fields) {
    fields->count = 0;
    for (int index = 1; index < tokens->count; index++) {
        const char *token = tokens->items[index];
        const char *separator = strchr(token, '=');
        if (separator == NULL || separator == token || separator[1] == '\0' ||
            strchr(separator + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(separator - token);
        if (key_length + 1 >= KEY_LEN || fields->count >= MAX_FIELDS) {
            return ST_SYNTAX;
        }
        char key[KEY_LEN];
        for (size_t offset = 0; offset < key_length; offset++) {
            key[offset] = (char)tolower((unsigned char)token[offset]);
        }
        key[key_length] = '\0';
        for (int prior = 0; prior < fields->count; prior++) {
            if (strcmp(fields->keys[prior], key) == 0) {
                return ST_SYNTAX;
            }
        }
        size_t value_length = strlen(separator + 1);
        if (value_length + 1 >= VALUE_LEN) {
            return ST_SYNTAX;
        }
        strcpy(fields->keys[fields->count], key);
        strcpy(fields->values[fields->count], separator + 1);
        fields->count++;
    }
    return ST_OK;
}

bool lex_has(const FieldMap *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const FieldMap *fields, const char *key) {
    for (int index = 0; index < fields->count; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return fields->values[index];
        }
    }
    return NULL;
}

StatusCode lex_validate(const FieldMap *fields, const char *allowed[], int allowed_count,
                        const char *required[], int required_count) {
    for (int index = 0; index < fields->count; index++) {
        bool matched = false;
        for (int slot = 0; slot < allowed_count; slot++) {
            if (strcmp(fields->keys[index], allowed[slot]) == 0) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < required_count; index++) {
        if (!lex_has(fields, required[index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

bool lex_parse_int(const char *text, int64_t minimum, int64_t maximum, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t position = 0;
    bool negative = false;
    if (text[position] == '+' || text[position] == '-') {
        negative = text[position] == '-';
        position++;
    }
    if (text[position] == '\0') {
        return false;
    }
    int64_t value = 0;
    while (text[position] != '\0') {
        char ch = text[position];
        if (ch < '0' || ch > '9' || value > 1000000000LL) {
            return false;
        }
        value = value * 10 + (ch - '0');
        position++;
    }
    if (negative) {
        value = -value;
    }
    if (value < minimum || value > maximum) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_choice(const char *value, const char *choices[], int choice_count, char *out) {
    if (value == NULL || strlen(value) >= VALUE_LEN) {
        return false;
    }
    char upper[VALUE_LEN];
    size_t length = strlen(value);
    for (size_t index = 0; index < length; index++) {
        upper[index] = (char)toupper((unsigned char)value[index]);
    }
    upper[length] = '\0';
    for (int index = 0; index < choice_count; index++) {
        if (strcmp(upper, choices[index]) == 0) {
            strcpy(out, upper);
            return true;
        }
    }
    return false;
}

bool lex_identifier(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '-' && text[index] != '_') {
            return false;
        }
    }
    return true;
}
