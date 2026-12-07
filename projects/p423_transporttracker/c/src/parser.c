/* Line tokenizer and strict scalar validation helpers. */

#include "app.h"

static bool is_space_char(char value)
{
    return value == ' ' || value == '\t' || value == '\n' || value == '\r';
}

static bool is_digit_char(char value)
{
    return value >= '0' && value <= '9';
}

static bool is_alpha_char(char value)
{
    return (value >= 'a' && value <= 'z') || (value >= 'A' && value <= 'Z');
}

static bool is_word_char(char value)
{
    return is_alpha_char(value) || is_digit_char(value);
}

void tokens_split(char *line, Tokens *out)
{
    size_t index = 0;
    size_t length = strlen(line);
    out->count = 0;
    while (index < length) {
        while (index < length && is_space_char(line[index])) {
            index++;
        }
        if (index >= length) {
            break;
        }
        if (out->count < MAX_TOKENS) {
            out->items[out->count] = line + index;
        }
        out->count++;
        while (index < length && !is_space_char(line[index])) {
            index++;
        }
        if (index < length) {
            line[index] = '\0';
            index++;
        }
    }
}

int parse_int_token(const char *token, int upper, int *out)
{
    int value = 0;
    size_t length = 0;
    size_t index = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    while (token[length] != '\0') {
        length++;
    }
    if (length > 10) {
        return 0;
    }
    for (index = 0; index < length; index++) {
        if (!is_digit_char(token[index])) {
            return 0;
        }
        value = value * 10 + (token[index] - '0');
        if (value > upper) {
            return 0;
        }
    }
    *out = value;
    return 1;
}

bool valid_id(const char *token)
{
    size_t length = 0;
    size_t index = 0;
    if (token == NULL) {
        return false;
    }
    while (token[length] != '\0') {
        length++;
    }
    if (length < 1 || length > 16) {
        return false;
    }
    for (index = 0; index < length; index++) {
        if (!is_word_char(token[index]) && token[index] != '_' && token[index] != '-') {
            return false;
        }
    }
    return true;
}

bool valid_line(const char *token)
{
    size_t length = 0;
    size_t index = 0;
    if (token == NULL) {
        return false;
    }
    while (token[length] != '\0') {
        length++;
    }
    if (length < 1 || length > 8) {
        return false;
    }
    for (index = 0; index < length; index++) {
        if (!is_word_char(token[index])) {
            return false;
        }
    }
    return true;
}

bool valid_mode(const char *token, bool allow_any)
{
    if (token == NULL) {
        return false;
    }
    if (allow_any && strcmp(token, "*") == 0) {
        return true;
    }
    return strcmp(token, "bus") == 0 || strcmp(token, "train") == 0 || strcmp(token, "taxi") == 0;
}
