#include "app.h"

#include <ctype.h>

void copy_upper(const char *source, char *target, size_t cap) {
    size_t i = 0;
    while (source[i] != '\0' && i + 1 < cap) {
        target[i] = (char)toupper((unsigned char)source[i]);
        i += 1;
    }
    target[i] = '\0';
}

int valid_id(const char *text) {
    size_t i = 0;
    size_t length = strlen(text);
    if (length == 0 || length > 24) {
        return 0;
    }
    while (text[i] != '\0') {
        char value = text[i];
        int letter = (value >= 'A' && value <= 'Z') ||
                     (value >= 'a' && value <= 'z');
        int digit = value >= '0' && value <= '9';
        if (!letter && !digit && value != '_') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_bounded(const char *token, int low, int high, int *value) {
    long long number = 0;
    size_t i = 0;
    int negative = 0;
    if (token[0] == '-') {
        negative = 1;
        i = 1;
    }
    if (token[i] == '\0') {
        return 0;
    }
    while (token[i] != '\0') {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
        number = number * 10 + (token[i] - '0');
        if (number > 1000000000LL) {
            return 0;
        }
        i += 1;
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

int valid_team(const char *token) {
    char value[4];
    copy_upper(token, value, sizeof(value));
    return strcmp(value, "A") == 0 || strcmp(value, "B") == 0;
}

int valid_type(const char *token) {
    char value[4];
    copy_upper(token, value, sizeof(value));
    return strcmp(value, "LT") == 0 || strcmp(value, "MT") == 0 ||
           strcmp(value, "HT") == 0;
}

int valid_kind(const char *token) {
    char value[8];
    copy_upper(token, value, sizeof(value));
    return strcmp(value, "REP") == 0 || strcmp(value, "AMMO") == 0 ||
           strcmp(value, "SHLD") == 0;
}

static void copy_token(const char *source, size_t length, char *target,
                       size_t cap, int *overflow) {
    if (length >= cap) {
        *overflow = 1;
        length = cap - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

void parse_line(const char *line, ParsedCommand *parsed) {
    size_t pos = 0;
    int token_index = 0;
    parsed->command[0] = '\0';
    parsed->argc = 0;
    parsed->overflow = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' &&
               isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (line[pos] != '\0' &&
               !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        size_t length = pos - start;
        if (token_index == 0) {
            copy_token(line + start, length, parsed->command,
                       sizeof(parsed->command), &parsed->overflow);
            for (size_t i = 0; parsed->command[i] != '\0'; i += 1) {
                parsed->command[i] =
                    (char)toupper((unsigned char)parsed->command[i]);
            }
        } else {
            if (parsed->argc >= MAX_ARGS) {
                parsed->overflow = 1;
            } else {
                copy_token(line + start, length,
                           parsed->args[parsed->argc], TOKEN_MAX,
                           &parsed->overflow);
                parsed->argc += 1;
            }
        }
        token_index += 1;
    }
}

Result result_error(const char *code) {
    Result result;
    result.ok = 0;
    snprintf(result.code, sizeof(result.code), "%s", code);
    result.text[0] = '\0';
    return result;
}

Result result_text(const char *text) {
    Result result;
    result.ok = 1;
    result.code[0] = '\0';
    snprintf(result.text, sizeof(result.text), "%s", text);
    return result;
}
