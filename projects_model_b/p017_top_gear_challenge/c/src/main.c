#include "common.h"

static int read_line(char *out, size_t cap, bool *too_long) {
    size_t length = 0;
    int ch;
    int saw = 0;
    bool over = false;
    while ((ch = fgetc(stdin)) != EOF) {
        saw = 1;
        if (ch == '\n') {
            break;
        }
        if (length + 1 < cap) {
            out[length] = (char)ch;
            length += 1;
        } else {
            over = true;
        }
    }
    out[length] = '\0';
    *too_long = over;
    return saw;
}

static void report(StatusCode status) {
    if (status != ST_OK) {
        printf("ERR %s\n", lex_status_name(status));
    }
}

static StatusCode dispatch(Registry *reg, Journal *journal, const char *command,
                           const FieldMap *fields) {
    if (strcmp(command, "INIT") == 0) {
        return ops_init(reg, journal, fields);
    }
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(reg, fields);
    }
    if (strcmp(command, "MOVE") == 0) {
        return ops_move(reg, journal, fields);
    }
    if (strcmp(command, "UNDO") == 0) {
        return ops_undo(reg, journal, fields);
    }
    if (strcmp(command, "SCORE") == 0) {
        return ops_score(reg, fields);
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return srch_leaderboard(reg, fields);
    }
    if (strcmp(command, "STATE") == 0) {
        return ops_state(reg, fields);
    }
    return ST_UNKNOWN;
}

int main(void) {
    Registry registry;
    Journal journal;
    char line[MAX_LINE + 1];
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int count = 0;
    bool over = false;
    StatusCode status;
    reg_init(&registry);
    jrn_init(&journal);
    while (read_line(line, sizeof(line), &over)) {
        if (over) {
            printf("ERR SYNTAX\n");
            continue;
        }
        status = lex_tokenize(line, tokens, &count);
        if (status != ST_OK) {
            report(status);
            continue;
        }
        if (count == 0) {
            continue;
        }
        char command[TOKEN_LEN];
        status = lex_command(tokens, count, command, sizeof(command));
        if (status != ST_OK) {
            report(status);
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        FieldMap fields;
        status = lex_fields(tokens, count, &fields);
        if (status != ST_OK) {
            report(status);
            continue;
        }
        status = dispatch(&registry, &journal, command, &fields);
        report(status);
    }
    return 0;
}
