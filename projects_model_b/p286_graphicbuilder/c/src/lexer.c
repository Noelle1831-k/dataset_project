#include "common.h"
#include <errno.h>

static void lex_arity(const char *name, int *minimum, int *maximum)
{
    *minimum = -1;
    *maximum = -1;
    if (strcmp(name, "DEFINE") == 0) { *minimum = 5; *maximum = 5; }
    else if (strcmp(name, "UPDATE") == 0) { *minimum = 3; *maximum = 3; }
    else if (strcmp(name, "REMOVE") == 0) { *minimum = 1; *maximum = 1; }
    else if (strcmp(name, "ROLLBACK") == 0) { *minimum = 0; *maximum = 1; }
    else if (strcmp(name, "FILTER") == 0) { *minimum = 1; *maximum = 2; }
    else if (strcmp(name, "LEADERBOARD") == 0) { *minimum = 1; *maximum = 1; }
    else if (strcmp(name, "REPORT") == 0) { *minimum = 0; *maximum = 0; }
    else if (strcmp(name, "INSPECT") == 0) { *minimum = 1; *maximum = 1; }
    else if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) {
        *minimum = 0; *maximum = 0;
    }
}

bool lex_parse_i64(const char *token, int64_t *value)
{
    char *end = NULL;
    long long parsed;
    if (token == NULL || token[0] == '\0') { return false; }
    errno = 0;
    parsed = strtoll(token, &end, 10);
    if (errno == ERANGE || end == token || end == NULL || *end != '\0') {
        return false;
    }
    *value = (int64_t)parsed;
    return true;
}

int lex_decode(const char *line, LexDecoded *out)
{
    char buffer[MAX_LINE_LEN];
    char *token;
    int minimum = 0;
    int maximum = 0;
    memset(out, 0, sizeof(*out));
    out->ok = true;
    if (line == NULL) { return 1; }
    snprintf(buffer, sizeof(buffer), "%s", line);
    token = strtok(buffer, " \t\r\n");
    if (token == NULL) { return 1; }
    snprintf(out->name, sizeof(out->name), "%s", token);
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        if (out->argc >= MAX_ARGS) { out->ok = false; return 0; }
        snprintf(out->argv[out->argc], MAX_TOKEN_LEN, "%s", token);
        out->argc += 1;
        token = strtok(NULL, " \t\r\n");
    }
    lex_arity(out->name, &minimum, &maximum);
    if (minimum >= 0 && (out->argc < minimum || out->argc > maximum)) {
        out->ok = false;
        return 0;
    }
    return 1;
}
