#include "common.h"

void cli_set_error(CliError *err, StatusCode status, const char *code) {
    if (err == NULL) {
        return;
    }
    err->status = status;
    snprintf(err->code, sizeof(err->code), "%s", code);
}

int lex_tokenize(const char *line, char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX]) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < LEX_TOKEN_MAX - 1) {
                tokens[count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
        if (count == LEX_MAX_TOKENS) {
            return -1;
        }
    }
    return count;
}

bool lex_parse_id(const char *token, char out[33], CliError *err) {
    const size_t length = strlen(token);
    if (length < 1 || length > 32) {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        const char ch = token[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            cli_set_error(err, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    snprintf(out, 33, "%s", token);
    return true;
}

bool lex_parse_int(const char *token, i64 low, i64 high, i64 *out, CliError *err) {
    if (*token == '\0' || *token == '+') {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    size_t index = token[0] == '-' ? 1 : 0;
    if (token[index] == '\0') {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    for (; token[index] != '\0'; index++) {
        if (!isdigit((unsigned char)token[index])) {
            cli_set_error(err, ST_BAD_ARG, "ARG");
            return false;
        }
    }
    char *end = NULL;
    const long long value = strtoll(token, &end, 10);
    if (*end != '\0' || value < low || value > high) {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    *out = (i64)value;
    return true;
}

bool lex_lower_choice(const char *token, const char *const names[], int count,
                      int *index, CliError *err) {
    char lowered[64];
    const size_t length = strlen(token);
    if (length == 0 || length >= sizeof(lowered)) {
        cli_set_error(err, ST_BAD_ARG, "ARG");
        return false;
    }
    for (size_t pos = 0; pos < length; pos++) {
        lowered[pos] = (char)tolower((unsigned char)token[pos]);
    }
    lowered[length] = '\0';
    for (int pos = 0; pos < count; pos++) {
        if (strcmp(lowered, names[pos]) == 0) {
            *index = pos;
            return true;
        }
    }
    cli_set_error(err, ST_BAD_ARG, "ARG");
    return false;
}

int lex_parse_pairs(char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX], int count,
                    Change changes[4], CliError *err) {
    int used = 0;
    for (int pos = 0; pos < count; pos++) {
        char *at = strchr(tokens[pos], '=');
        if (at == NULL || at == tokens[pos] || at[1] == '\0') {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        const char *key = tokens[pos];
        char probe[24];
        snprintf(probe, sizeof(probe), "%.*s", (int)(at - tokens[pos]), tokens[pos]);
        if (strcmp(probe, "style") != 0 && strcmp(probe, "width") != 0 &&
            strcmp(probe, "border") != 0 && strcmp(probe, "effect") != 0) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        for (int prior = 0; prior < used; prior++) {
            if (strcmp(changes[prior].key, probe) == 0) {
                cli_set_error(err, ST_BAD_ARG, "SYNTAX");
                return -1;
            }
        }
        if (used == 4) {
            cli_set_error(err, ST_BAD_ARG, "SYNTAX");
            return -1;
        }
        snprintf(changes[used].key, sizeof(changes[used].key), "%s", key);
        changes[used].key[(size_t)(at - tokens[pos])] = '\0';
        snprintf(changes[used].value, sizeof(changes[used].value), "%s", at + 1);
        used++;
    }
    if (used == 0) {
        cli_set_error(err, ST_BAD_ARG, "SYNTAX");
        return -1;
    }
    return used;
}
