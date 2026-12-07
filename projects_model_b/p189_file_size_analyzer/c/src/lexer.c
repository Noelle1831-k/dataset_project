#include "common.h"

static StatusCode parse_uint(const char *token, int64_t low, int64_t high,
                             int64_t *value) {
    int64_t parsed = 0;
    if (token[0] == '\0') return ST_BAD_ARG;
    for (size_t i = 0; token[i] != '\0'; ++i) {
        if (token[i] < '0' || token[i] > '9') return ST_BAD_ARG;
        parsed = parsed * 10 + (token[i] - '0');
        if (parsed > high) return ST_BAD_ARG;
    }
    if (parsed < low) return ST_BAD_ARG;
    *value = parsed;
    return ST_OK;
}

static bool category_valid(const char *token, bool wildcard) {
    size_t len = strlen(token);
    if (wildcard && strcmp(token, "*") == 0) return true;
    if (len == 0 || len > 32) return false;
    if (token[0] < 'a' || token[0] > 'z') return false;
    for (size_t i = 0; i < len; ++i) {
        char ch = token[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
              ch == '_')) return false;
    }
    return true;
}

static bool path_valid(const char *token) {
    size_t len = strlen(token);
    if (len == 0 || len > 64) return false;
    for (size_t i = 0; i < len; ++i) {
        if (isspace((unsigned char)token[i])) return false;
    }
    return true;
}

static size_t tokenize(const char *line, char tokens[8][96]) {
    size_t count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) ++pos;
        if (line[pos] == '\0') break;
        if (count >= 8) return 9;
        size_t used = 0;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            if (used < 95) tokens[count][used++] = line[pos];
            ++pos;
        }
        tokens[count][used] = '\0';
        ++count;
    }
    return count;
}

StatusCode lex_parse_line(const char *line, Request *request) {
    char tokens[8][96];
    memset(request, 0, sizeof(Request));
    size_t count = tokenize(line, tokens);
    if (count == 0) {
        strcpy(request->cmd, "SKIP");
        return ST_OK;
    }
    if (count > 7) return ST_SYNTAX;
    size_t len = strlen(tokens[0]);
    if (len >= sizeof(request->cmd)) return ST_SYNTAX;
    for (size_t i = 0; i < len; ++i) {
        request->cmd[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    if (strcmp(request->cmd, "EXIT") == 0 || strcmp(request->cmd, "QUIT") == 0) {
        if (count != 1) return ST_SYNTAX;
        strcpy(request->cmd, "EXIT");
        return ST_OK;
    }
    size_t expected = 999;
    if (strcmp(request->cmd, "REGISTER") == 0) expected = 4;
    else if (strcmp(request->cmd, "UPDATE") == 0) expected = 3;
    else if (strcmp(request->cmd, "REMOVE") == 0) expected = 1;
    else if (strcmp(request->cmd, "FILTER") == 0) expected = 3;
    else if (strcmp(request->cmd, "LEADERBOARD") == 0) expected = 1;
    else if (strcmp(request->cmd, "REPORT") == 0) expected = 0;
    else if (strcmp(request->cmd, "ROLLBACK") == 0) expected = 1;
    if (expected == 999 || count - 1 != expected) return ST_SYNTAX;
    if (strcmp(request->cmd, "REGISTER") == 0) {
        if (parse_uint(tokens[1], 1, 999999, &request->id) != ST_OK) return ST_BAD_ARG;
        if (!path_valid(tokens[2])) return ST_BAD_ARG;
        if (parse_uint(tokens[3], 0, 2147483647, &request->size) != ST_OK) return ST_BAD_ARG;
        if (!category_valid(tokens[4], false)) return ST_BAD_ARG;
        strcpy(request->path, tokens[2]);
        strcpy(request->category, tokens[4]);
    } else if (strcmp(request->cmd, "UPDATE") == 0) {
        if (parse_uint(tokens[1], 1, 999999, &request->id) != ST_OK) return ST_BAD_ARG;
        if (parse_uint(tokens[2], 0, 2147483647, &request->size) != ST_OK) return ST_BAD_ARG;
        if (!category_valid(tokens[3], false)) return ST_BAD_ARG;
        strcpy(request->category, tokens[3]);
    } else if (strcmp(request->cmd, "REMOVE") == 0) {
        if (parse_uint(tokens[1], 1, 999999, &request->id) != ST_OK) return ST_BAD_ARG;
    } else if (strcmp(request->cmd, "FILTER") == 0) {
        if (!category_valid(tokens[1], true)) return ST_BAD_ARG;
        if (parse_uint(tokens[2], 0, 2147483647, &request->low) != ST_OK) return ST_BAD_ARG;
        if (parse_uint(tokens[3], 0, 2147483647, &request->high) != ST_OK) return ST_BAD_ARG;
        if (request->low > request->high) return ST_BAD_ARG;
        strcpy(request->category, tokens[1]);
    } else if (strcmp(request->cmd, "LEADERBOARD") == 0) {
        if (parse_uint(tokens[1], 1, 100, &request->limit) != ST_OK) return ST_BAD_ARG;
    } else if (strcmp(request->cmd, "ROLLBACK") == 0) {
        if (parse_uint(tokens[1], 0, 10000, &request->steps) != ST_OK) return ST_BAD_ARG;
    }
    return ST_OK;
}
