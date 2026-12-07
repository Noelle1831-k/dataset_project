#include "common.h"

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return max_tokens;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

bool lex_is_id(const char *text) {
    const size_t length = strlen(text);
    if (length == 0 || length > DOM_MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        const char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_') {
            return false;
        }
    }
    return true;
}

const char *lex_signed(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (*text == '\0') {
        return "VALUE";
    }
    size_t index = 0;
    bool negative = false;
    if (text[index] == '-') {
        negative = true;
        index += 1;
    }
    if (text[index] == '\0') {
        return "VALUE";
    }
    int64_t value = 0;
    for (; text[index] != '\0'; index += 1) {
        if (!isdigit((unsigned char)text[index])) {
            return "VALUE";
        }
        if (value > 1000000000LL) {
            return "RANGE";
        }
        value = value * 10 + (text[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = value;
    return NULL;
}

const char *lex_unsigned(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (*text == '\0') {
        return "RANGE";
    }
    int64_t value = 0;
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        if (!isdigit((unsigned char)text[index])) {
            return "RANGE";
        }
        if (value > 1000000000LL) {
            return "RANGE";
        }
        value = value * 10 + (text[index] - '0');
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = value;
    return NULL;
}

const char *lex_columns(const char *text, int ncols, int64_t *out) {
    char parts[DOM_MAX_COLS + 1][32];
    int count = 0;
    const char *start = text;
    while (true) {
        const char *comma = strchr(start, ',');
        const size_t length = comma == NULL ? strlen(start) : (size_t)(comma - start);
        if (count >= DOM_MAX_COLS || length >= sizeof(parts[0])) {
            return "SHAPE";
        }
        memcpy(parts[count], start, length);
        parts[count][length] = '\0';
        count += 1;
        if (comma == NULL) {
            break;
        }
        start = comma + 1;
    }
    if (count != ncols) {
        return "SHAPE";
    }
    for (int index = 0; index < ncols; index += 1) {
        const char *code = lex_signed(parts[index], DOM_MIN_CELL, DOM_MAX_CELL, &out[index]);
        if (code != NULL) {
            return code;
        }
    }
    return NULL;
}
