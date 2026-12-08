#include "common.h"

const char *st_code_name(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "BAD_ARG";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EMPTY:
        return "EMPTY_HISTORY";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_NO_GAME:
        return "NO_GAME";
    case ST_GAME_OVER:
        return "GAME_OVER";
    case ST_NOT_ADJACENT:
        return "NOT_ADJACENT";
    case ST_SAME_COLOR:
        return "SAME_COLOR";
    case ST_NO_MATCH:
        return "NO_MATCH";
    case ST_UNKNOWN:
    default:
        return "UNKNOWN_CMD";
    }
}

static bool lex_decode_int(const char *token, int64_t *result) {
    size_t index = 0;
    int sign = 1;
    int64_t value = 0;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    for (; token[index] != '\0'; ++index) {
        unsigned char letter = (unsigned char)token[index];
        if (!isdigit(letter)) {
            return false;
        }
        value = value * 10 + (int64_t)(letter - (unsigned char)'0');
        if (value > INT_LIMIT) {
            return false;
        }
    }
    *result = sign * value;
    return true;
}

static bool lex_known(const char *command) {
    return strcmp(command, "INIT") == 0 || strcmp(command, "SWAP") == 0 ||
           strcmp(command, "UNDO") == 0 || strcmp(command, "FILTER") == 0 ||
           strcmp(command, "BOARD") == 0 || strcmp(command, "STATS") == 0 ||
           strcmp(command, "QUIT") == 0 || strcmp(command, "EXIT") == 0;
}

int lex_command_arity(const char *command) {
    if (strcmp(command, "UNDO") == 0 || strcmp(command, "BOARD") == 0 ||
        strcmp(command, "STATS") == 0 || strcmp(command, "QUIT") == 0 ||
        strcmp(command, "EXIT") == 0) {
        return 0;
    }
    if (strcmp(command, "SWAP") == 0) {
        return 4;
    }
    if (strcmp(command, "FILTER") == 0) {
        return 1;
    }
    return strcmp(command, "INIT") == 0 ? -1 : 0;
}

void lex_parse_line(const char *line, ParsedLine *out) {
    char *buffer;
    char *token;
    size_t length;
    size_t arg_count = 0;
    int index;
    const char *probe = line;

    out->blank = false;
    out->command[0] = '\0';
    out->nargs = 0U;
    out->status = ST_OK;
    while (*probe != '\0' && isspace((unsigned char)*probe)) {
        ++probe;
    }
    if (*probe == '\0') {
        out->blank = true;
        return;
    }
    length = strlen(line);
    buffer = (char *)malloc(length + 1U);
    if (buffer == NULL) {
        out->status = ST_SYNTAX;
        return;
    }
    memcpy(buffer, line, length + 1U);
    token = strtok(buffer, " \t\r\n\v\f");
    if (token == NULL) {
        free(buffer);
        out->blank = true;
        return;
    }
    for (index = 0; token[index] != '\0' && index < COMMAND_CAP - 1; ++index) {
        out->command[index] = (char)toupper((unsigned char)token[index]);
    }
    out->command[index] = '\0';
    if (!lex_known(out->command)) {
        out->status = ST_UNKNOWN;
        free(buffer);
        return;
    }
    token = strtok(NULL, " \t\r\n\v\f");
    while (token != NULL) {
        int64_t value = 0;
        if (arg_count >= (size_t)MAX_LINE_TOKENS || arg_count >= (size_t)MAX_ARGS) {
            out->status = ST_SYNTAX;
            free(buffer);
            return;
        }
        if (!lex_decode_int(token, &value)) {
            out->status = ST_SYNTAX;
            free(buffer);
            return;
        }
        out->args[arg_count] = value;
        ++arg_count;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    out->nargs = arg_count;
    free(buffer);
}
