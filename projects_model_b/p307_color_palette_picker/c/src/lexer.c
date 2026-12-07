#include "common.h"

static int command_arity(const char *command) {
    if (strcmp(command, "CREATE") == 0) {
        return 1;
    }
    if (strcmp(command, "ADD") == 0 || strcmp(command, "UPDATE") == 0 ||
        strcmp(command, "FILTER") == 0) {
        return 3;
    }
    if (strcmp(command, "REMOVE") == 0 || strcmp(command, "PALETTE") == 0 ||
        strcmp(command, "ROLLBACK") == 0) {
        return 2;
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        return 0;
    }
    return -1;
}

bool lex_tokenize(const char *line, char tokens[][32], int *count) {
    const char *cursor = line;
    int used = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t length = (size_t)(cursor - start);
        if (used >= 4 || length == 0 || length >= 32) {
            return false;
        }
        memcpy(tokens[used], start, length);
        tokens[used][length] = '\0';
        used++;
    }
    *count = used;
    return true;
}

bool lex_decode_project(const char *token, char *out) {
    size_t length = strlen(token);
    if (length == 0 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = token[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    memcpy(out, token, length + 1);
    return true;
}

bool lex_decode_hex(const char *token, char *out) {
    if (strlen(token) != 6) {
        return false;
    }
    for (int i = 0; i < 6; i++) {
        char ch = token[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'F';
        bool lower = ch >= 'a' && ch <= 'f';
        if (!digit && !upper && !lower) {
            return false;
        }
        out[i] = (char)toupper((unsigned char)ch);
    }
    out[6] = '\0';
    return true;
}

bool lex_decode_uint(const char *token, int64_t low, int64_t high,
                     int64_t *out) {
    size_t length = strlen(token);
    if (length == 0 || length > 9) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    int64_t value = strtoll(token, NULL, 10);
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_decode_bucket(const char *token, int64_t *out) {
    if (strcmp(token, "*") == 0) {
        *out = -1;
        return true;
    }
    return lex_decode_uint(token, 0, 15, out);
}

void lex_parse(const char *line, ParsedCommand *out) {
    char tokens[4][32];
    int count = 0;
    out->ok = false;
    out->argc = 0;
    out->error = ST_OK;
    if (!lex_tokenize(line, tokens, &count)) {
        out->error = ST_SYNTAX;
        return;
    }
    if (count == 0) {
        out->error = ST_EMPTY;
        return;
    }
    char command[16];
    size_t length = strlen(tokens[0]);
    if (length >= sizeof(command)) {
        out->error = ST_SYNTAX;
        return;
    }
    for (size_t i = 0; i <= length; i++) {
        command[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    int arity = command_arity(command);
    if (arity < 0) {
        out->error = ST_UNKNOWN;
        return;
    }
    if (count - 1 != arity) {
        out->error = ST_SYNTAX;
        return;
    }
    out->ok = true;
    memcpy(out->command, command, length + 1);
    out->argc = arity;
    for (int i = 0; i < arity; i++) {
        memcpy(out->args[i], tokens[i + 1], strlen(tokens[i + 1]) + 1);
    }
}

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_OK:
            return "OK";
        case ST_BAD_ARG:
            return "BAD_ARG";
        case ST_BAD_ID:
            return "BAD_ID";
        case ST_BAD_HEX:
            return "BAD_HEX";
        case ST_BAD_WEIGHT:
            return "BAD_WEIGHT";
        case ST_BAD_BUCKET:
            return "BAD_BUCKET";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_EXISTS:
            return "EXISTS";
        case ST_CAPACITY:
            return "CAPACITY";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_UNKNOWN:
            return "UNKNOWN";
        case ST_EMPTY:
            return "EMPTY";
        case ST_INTERNAL:
            return "INTERNAL";
    }
    return "INTERNAL";
}
