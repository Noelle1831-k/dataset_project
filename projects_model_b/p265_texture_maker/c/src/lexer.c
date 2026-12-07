#include "common.h"
#include <errno.h>

const char *lex_status_name(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_EXISTS: return "EXISTS";
    case ST_RANGE: return "RANGE";
    case ST_MODE: return "MODE";
    case ST_STATE: return "STATE";
    case ST_SYNTAX: return "SYNTAX";
    case ST_UNKNOWN: return "UNKNOWN";
    case ST_LIMIT: return "LIMIT";
    default: return "INTERNAL";
    }
}

StatusCode lex_parse_line(const char *line, CommandId *cmd, TokenList *tokens) {
    char work[2048];
    strcpy(work, line);
    tokens->count = 0;
    char *part = strtok(work, " \t\r\n");
    if (part == NULL) return ST_EMPTY;
    while (part != NULL) {
        if (tokens->count >= MAX_TOKENS) return ST_SYNTAX;
        if (strlen(part) >= TOKEN_MAX) return ST_BAD_ARG;
        strcpy(tokens->item[tokens->count], part);
        tokens->count++;
        part = strtok(NULL, " \t\r\n");
    }
    lex_upper(tokens->item[0]);
    const char *name = tokens->item[0];
    if (strcmp(name, "CREATE") == 0) *cmd = CMD_CREATE;
    else if (strcmp(name, "BRUSH") == 0) *cmd = CMD_BRUSH;
    else if (strcmp(name, "NOISE") == 0) *cmd = CMD_NOISE;
    else if (strcmp(name, "BLEND") == 0) *cmd = CMD_BLEND;
    else if (strcmp(name, "ROLLBACK") == 0) *cmd = CMD_ROLLBACK;
    else if (strcmp(name, "REPORT") == 0) *cmd = CMD_REPORT;
    else if (strcmp(name, "LEADERBOARD") == 0) *cmd = CMD_LEADERBOARD;
    else if (strcmp(name, "EXIT") == 0) *cmd = CMD_EXIT;
    else if (strcmp(name, "QUIT") == 0) *cmd = CMD_QUIT;
    else return ST_UNKNOWN;
    if (*cmd != CMD_EXIT && *cmd != CMD_QUIT) {
        int need = (*cmd == CMD_CREATE || *cmd == CMD_NOISE || *cmd == CMD_BLEND) ? 4 : 0;
        if (*cmd == CMD_BRUSH) need = 6;
        else if (*cmd == CMD_ROLLBACK || *cmd == CMD_LEADERBOARD) need = 2;
        else if (*cmd == CMD_REPORT) need = 1;
        if (tokens->count - 1 != need) return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_decode_id(const char *text, char out[MAX_ID + 1]) {
    size_t length = strlen(text);
    if (length < 1 || length > MAX_ID) return ST_BAD_ARG;
    for (size_t i = 0; i < length; i++) {
        unsigned char ch = (unsigned char)text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')
            || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) return ST_BAD_ARG;
    }
    strcpy(out, text);
    return ST_OK;
}

StatusCode lex_to_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    char *end = NULL;
    errno = 0;
    long long parsed = strtoll(text, &end, 10);
    if (errno != 0 || end == text || *end != '\0') return ST_BAD_ARG;
    if (parsed < low || parsed > high) return ST_BAD_ARG;
    *value = (int64_t)parsed;
    return ST_OK;
}

void lex_upper(char *text) {
    for (size_t i = 0; text[i] != '\0'; i++) text[i] = (char)toupper((unsigned char)text[i]);
}
