#include "app.h"
#include <errno.h>

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *part = strtok(line, " \t\r\n");
    while (part != NULL && count < max_tokens) {
        tokens[count] = part;
        count += 1;
        part = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_int(const char *tok, long long lo, long long hi, long long *value) {
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    const char *p = tok;
    if (*p == '+' || *p == '-') {
        p += 1;
    }
    if (*p == '\0') {
        return false;
    }
    for (const char *q = p; *q != '\0'; q += 1) {
        if (*q < '0' || *q > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(tok, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return false;
    }
    if (parsed < lo || parsed > hi) {
        return false;
    }
    *value = parsed;
    return true;
}

int parse_type(const char *tok) {
    if (strcmp(tok, "HOTEL") == 0) {
        return KIND_HOTEL;
    }
    if (strcmp(tok, "RESTAURANT") == 0) {
        return KIND_RESTAURANT;
    }
    if (strcmp(tok, "WATER") == 0) {
        return KIND_WATER;
    }
    if (strcmp(tok, "SPA") == 0) {
        return KIND_SPA;
    }
    return 0;
}

int parse_pref(const char *tok) {
    if (strcmp(tok, "ANY") == 0) {
        return PREF_ANY;
    }
    return parse_type(tok);
}

const char *type_name(int kind) {
    if (kind == KIND_HOTEL) {
        return "HOTEL";
    }
    if (kind == KIND_RESTAURANT) {
        return "RESTAURANT";
    }
    if (kind == KIND_WATER) {
        return "WATER";
    }
    return "SPA";
}

int command_of(const char *tok) {
    if (strcmp(tok, "INIT") == 0) {
        return CMD_INIT;
    }
    if (strcmp(tok, "BUILD") == 0) {
        return CMD_BUILD;
    }
    if (strcmp(tok, "GUEST") == 0) {
        return CMD_GUEST;
    }
    if (strcmp(tok, "STEP") == 0) {
        return CMD_STEP;
    }
    if (strcmp(tok, "UNDO") == 0) {
        return CMD_UNDO;
    }
    if (strcmp(tok, "REPORT") == 0) {
        return CMD_REPORT;
    }
    if (strcmp(tok, "RANK") == 0) {
        return CMD_RANK;
    }
    if (strcmp(tok, "QUIT") == 0) {
        return CMD_QUIT;
    }
    return 0;
}

bool arity(int count, int expected) {
    return count == expected;
}
