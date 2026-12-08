#include "common.h"

int lex_split(char *line, char *tokens[], int max_tokens) {
    char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool lex_identifier(const char *text) {
    size_t length = text == NULL ? 0 : strlen(text);
    if (length < 1 || length > PLAYER_ID_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_game_code(const char *text) {
    size_t length = text == NULL ? 0 : strlen(text);
    if (length < 2 || length > GAME_CODE_MAX) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!(ch >= 'A' && ch <= 'Z') && !(ch >= '0' && ch <= '9')) {
            return false;
        }
    }
    return true;
}

bool lex_strategy_token(const char *text) {
    return strcmp(text, "AGGRO") == 0 || strcmp(text, "BALANCED") == 0 ||
           strcmp(text, "DEFENSIVE") == 0;
}

bool lex_number(const char *text, int64_t *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    int64_t parsed = 0;
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        int digit = *cursor - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    *value = parsed;
    return true;
}

StatusCode lex_checked(const char *text, int64_t low, int64_t high,
                       int64_t *value) {
    int64_t parsed = 0;
    if (!lex_number(text, &parsed)) {
        return ST_BAD_ARG;
    }
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *value = parsed;
    return ST_OK;
}

bool lex_command_shape(int argc, char *argv[]) {
    if (argc < 1) {
        return false;
    }
    const char *name = argv[0];
    if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) {
        return argc == 1;
    }
    if (strcmp(name, "REGISTER") == 0) return argc == 5;
    if (strcmp(name, "RECORD") == 0) return argc == 4;
    if (strcmp(name, "PREDICT") == 0) return argc == 3;
    if (strcmp(name, "INSPECT") == 0 || strcmp(name, "STATS") == 0 ||
        strcmp(name, "ROLLBACK") == 0) {
        return argc == 2;
    }
    if (strcmp(name, "LEADERBOARD") == 0) {
        return argc == 2 || argc == 3;
    }
    return false;
}

const char *lex_status_text(StatusCode status) {
    if (status == ST_BAD_ARG) return "ERR ARG";
    if (status == ST_RANGE) return "ERR RANGE";
    if (status == ST_NOT_FOUND) return "ERR NOTFOUND";
    if (status == ST_EMPTY) return "ERR EMPTY";
    if (status == ST_DUP) return "ERR DUP";
    if (status == ST_SYNTAX) return "ERR SYNTAX";
    return "";
}
