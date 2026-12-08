#include "common.h"

void lex_tokenize(const char *line, TokenList *tokens) {
    int index = 0;
    size_t position = 0;
    tokens->count = 0;
    while (line[position] != '\0' && index < TOKEN_CAPACITY) {
        while (line[position] != '\0' && isspace((unsigned char)line[position])) {
            position++;
        }
        if (line[position] == '\0') {
            break;
        }
        int length = 0;
        while (line[position] != '\0' && !isspace((unsigned char)line[position])) {
            if (length < TOKEN_LENGTH - 1) {
                tokens->items[index][length] = line[position];
                length++;
            }
            position++;
        }
        tokens->items[index][length] = '\0';
        index++;
    }
    tokens->count = index;
}

bool lex_valid_identifier(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 32) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        unsigned char value = (unsigned char)text[index];
        if (value != '_' && value != '-' && !isalnum(value)) {
            return false;
        }
    }
    return true;
}

bool lex_valid_path(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 80) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        unsigned char value = (unsigned char)text[index];
        if (value != '.' && value != '_' && value != '/' && value != '-' && !isalnum(value)) {
            return false;
        }
    }
    return true;
}

bool lex_parse_uint(const char *text, int64_t low, int64_t high, int64_t *value) {
    if (text[0] == '\0') {
        return false;
    }
    int64_t result = 0;
    for (size_t index = 0; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        result = result * 10 + (text[index] - '0');
        if (result > high) {
            return false;
        }
    }
    if (result < low) {
        return false;
    }
    *value = result;
    return true;
}

void lex_command(const TokenList *tokens, char *output, size_t capacity) {
    if (tokens->count == 0 || capacity == 0) {
        if (capacity > 0) {
            output[0] = '\0';
        }
        return;
    }
    size_t length = strlen(tokens->items[0]);
    if (length >= capacity) {
        length = capacity - 1;
    }
    for (size_t index = 0; index < length; index++) {
        output[index] = (char)toupper((unsigned char)tokens->items[0][index]);
    }
    output[length] = '\0';
}
