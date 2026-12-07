#include "common.h"

int lex_tokenize(const char *line, char tokens[][TOKEN_LEN], int cap) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length && count < cap) {
        while (index < length && isspace((unsigned char)line[index])) index++;
        if (index >= length) break;
        size_t start = index;
        while (index < length && !isspace((unsigned char)line[index])) index++;
        size_t span = index - start;
        if (span >= TOKEN_LEN) span = TOKEN_LEN - 1;
        memcpy(tokens[count], line + start, span);
        tokens[count][span] = '\0';
        count++;
    }
    return count;
}

bool lex_int(const char *token, int64_t *value) {
    if (token == NULL || token[0] == '\0') return false;
    size_t offset = token[0] == '-' ? 1 : 0;
    size_t length = strlen(token + offset);
    if (length == 0 || length > 12) return false;
    for (size_t index = offset; token[index] != '\0'; index++) {
        if (token[index] < '0' || token[index] > '9') return false;
    }
    char digits[13];
    memcpy(digits, token + offset, length);
    digits[length] = '\0';
    int64_t parsed = strtoll(digits, NULL, 10);
    *value = offset == 1 ? -parsed : parsed;
    return true;
}

bool lex_id(const char *token) {
    if (token == NULL || token[0] == '\0') return false;
    size_t length = strlen(token);
    if (length > 16 || !isalpha((unsigned char)token[0])) return false;
    for (size_t index = 1; index < length; index++) {
        unsigned char ch = (unsigned char)token[index];
        if (!isalnum(ch) && ch != '_') return false;
    }
    return true;
}

void lex_upper(const char *source, char *target, size_t cap) {
    size_t index = 0;
    if (cap == 0) return;
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index++;
    }
    target[index] = '\0';
}

bool lex_split_filter(const char *token, char *field, size_t field_cap,
                      char *op, size_t op_cap, char *value, size_t value_cap) {
    const char *operators[5] = {"<=", ">=", "=", "<", ">"};
    for (int index = 0; index < 5; index++) {
        const char *found = strstr(token, operators[index]);
        if (found == NULL || found == token || found[strlen(operators[index])] == '\0') {
            continue;
        }
        size_t left = (size_t)(found - token);
        size_t op_len = strlen(operators[index]);
        if (left >= field_cap || op_len >= op_cap) continue;
        memcpy(field, token, left);
        field[left] = '\0';
        memcpy(op, operators[index], op_len);
        op[op_len] = '\0';
        size_t right = strlen(found + op_len);
        if (right >= value_cap) return false;
        memcpy(value, found + op_len, right);
        value[right] = '\0';
        return true;
    }
    return false;
}

void str_append(char *buffer, size_t cap, size_t *used, const char *format, ...) {
    if (*used >= cap) return;
    va_list args;
    va_start(args, format);
    vsnprintf(buffer + *used, cap - *used, format, args);
    va_end(args);
    size_t added = strlen(buffer + *used);
    *used += added;
}
