#include "common.h"

bool lex_tokens(const char *line, TokenList *tokens) {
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
        if (tokens->count >= TOKEN_MAX) {
            return false;
        }
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            if (length + 1 >= TOKEN_LEN) {
                return false;
            }
            tokens->text[tokens->count][length] = line[index];
            length += 1;
            index += 1;
        }
        tokens->text[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return true;
}

bool lex_parse_i64(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    int64_t parsed = 0;
    while (text[index] != '\0') {
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        parsed = parsed * 10 + (text[index] - '0');
        if (parsed > 1000000000LL) {
            return false;
        }
        index += 1;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool lex_id_ok(int64_t value) { return value >= 1 && value <= 999999; }
bool lex_start_ok(int64_t value) { return value >= 0 && value <= 1439; }
bool lex_duration_ok(int64_t value) { return value >= 1 && value <= 600; }
bool lex_priority_ok(int64_t value) { return value >= 1 && value <= 5; }
bool lex_steps_ok(int64_t value) { return value >= 0 && value <= 100000; }
bool lex_limit_ok(int64_t value) { return value >= 0 && value <= 100000; }

bool lex_name_ok(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 32) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_window_ok(int64_t start, int64_t end) {
    return lex_start_ok(start) && end > start && end <= DAY_MINUTES;
}
