#include "app.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>

int tokenize_line(const char *line, TokenList *tokens) {
    size_t index = 0;
    tokens->count = 0;
    while (line[index] != '\0' && tokens->count < MAX_TOKENS) {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int length = 0;
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            if (length < TOKEN_LEN - 1) {
                tokens->items[tokens->count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count += 1;
    }
    return tokens->count;
}

int parse_int(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    for (size_t index = start; token[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)token[index])) {
            return 0;
        }
    }
    errno = 0;
    char *end = NULL;
    long value = strtol(token, &end, 10);
    if (errno == ERANGE || end == token || *end != '\0') {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

const char *parse_init(const TokenList *tokens, InitArgs *out) {
    if (tokens->count != 4) {
        return "ERR SYNTAX";
    }
    if (!parse_int(tokens->items[1], 1, 12, &out->width)) {
        return "ERR ARG";
    }
    if (!parse_int(tokens->items[2], 1, 12, &out->height)) {
        return "ERR ARG";
    }
    const char *mask = tokens->items[3];
    if ((int)strlen(mask) != out->width * out->height) {
        return "ERR ARG";
    }
    for (size_t index = 0; mask[index] != '\0'; ++index) {
        if (mask[index] != '0' && mask[index] != '1') {
            return "ERR ARG";
        }
    }
    strcpy(out->mask, mask);
    return NULL;
}

const char *parse_add(const TokenList *tokens, AddArgs *out) {
    if (tokens->count != 4) {
        return "ERR SYNTAX";
    }
    if (!parse_int(tokens->items[1], 1, 999, &out->id)) {
        return "ERR ARG";
    }
    const char *kind = tokens->items[2];
    if (strlen(kind) != 1) {
        return "ERR ARG";
    }
    out->kind = (char)toupper((unsigned char)kind[0]);
    if (out->kind != 'S' && out->kind != 'T' && out->kind != 'C') {
        return "ERR ARG";
    }
    if (!parse_int(tokens->items[3], 1, 4, &out->size)) {
        return "ERR ARG";
    }
    return NULL;
}

const char *parse_place(const TokenList *tokens, PlaceArgs *out) {
    if (tokens->count != 4) {
        return "ERR SYNTAX";
    }
    if (!parse_int(tokens->items[1], 1, 999, &out->id)) {
        return "ERR ARG";
    }
    if (!parse_int(tokens->items[2], -50, 50, &out->x)) {
        return "ERR ARG";
    }
    if (!parse_int(tokens->items[3], -50, 50, &out->y)) {
        return "ERR ARG";
    }
    return NULL;
}

const char *parse_rotate(const TokenList *tokens, int *out) {
    if (tokens->count != 2) {
        return "ERR SYNTAX";
    }
    if (!parse_int(tokens->items[1], 1, 999, out)) {
        return "ERR ARG";
    }
    return NULL;
}

const char *parse_remove(const TokenList *tokens, int *out) {
    if (tokens->count != 2) {
        return "ERR SYNTAX";
    }
    if (!parse_int(tokens->items[1], 1, 999, out)) {
        return "ERR ARG";
    }
    return NULL;
}

const char *parse_undo(const TokenList *tokens, int *out) {
    if (tokens->count == 1) {
        *out = 1;
        return NULL;
    }
    if (tokens->count != 2) {
        return "ERR SYNTAX";
    }
    if (!parse_int(tokens->items[1], 1, 99, out)) {
        return "ERR ARG";
    }
    return NULL;
}

const char *parse_empty(const TokenList *tokens) {
    if (tokens->count != 1) {
        return "ERR SYNTAX";
    }
    return NULL;
}
