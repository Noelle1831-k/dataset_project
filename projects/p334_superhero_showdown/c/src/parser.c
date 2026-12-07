#include "app.h"

#include <ctype.h>
#include <errno.h>
#include <stdarg.h>
#include <limits.h>

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0' || count >= max_tokens) {
            break;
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

int valid_token(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_TOKEN) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') {
            return 0;
        }
    }
    return 1;
}

int parse_int(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (errno == ERANGE || end == text || *end != '\0') {
        return 0;
    }
    *value = parsed;
    return 1;
}

ParseResult parse_bounded(const char *text, long long low, long long high) {
    ParseResult result;
    result.value = 0;
    strcpy(result.code, "");
    long long value = 0;
    if (!parse_int(text, &value)) {
        strcpy(result.code, "ARG");
        return result;
    }
    if (value < low || value > high) {
        strcpy(result.code, "RANGE");
        return result;
    }
    result.value = value;
    return result;
}

int result_ok(ParseResult result) {
    return result.code[0] == '\0';
}

void appendf(char *output, size_t capacity, const char *format, ...) {
    size_t used = strlen(output);
    if (used >= capacity - 1) {
        return;
    }
    va_list args;
    va_start(args, format);
    vsnprintf(output + used, capacity - used, format, args);
    va_end(args);
}

void uppercase(char *text) {
    for (size_t i = 0; text[i] != '\0'; i += 1) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}
