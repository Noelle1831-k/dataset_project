#include "common.h"

static Registry registry;
static Journal journal;

static bool blank_line(const char *line) {
    for (size_t i = 0; line[i] != '\0'; ++i) {
        if (!isspace((unsigned char)line[i])) {
            return false;
        }
    }
    return true;
}

static bool known_command(const char *command) {
    static const char *COMMANDS[] = {"REGISTER", "DUEL", "ACT", "ROLLBACK",
                                     "FILTER", "LEADERBOARD", "REPORT"};
    for (int i = 0; i < 7; ++i) {
        if (strcmp(command, COMMANDS[i]) == 0) {
            return true;
        }
    }
    return false;
}

static const char *dispatch(const char *command, const Pairs *pairs, OutLines *out) {
    if (strcmp(command, "REGISTER") == 0) return ops_register(&registry, &journal, pairs, out);
    if (strcmp(command, "DUEL") == 0) return ops_duel(&registry, &journal, pairs, out);
    if (strcmp(command, "ACT") == 0) return ops_act(&registry, &journal, pairs, out);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(&registry, &journal, pairs, out);
    if (strcmp(command, "FILTER") == 0) return srch_filter(&registry, pairs, out);
    if (strcmp(command, "LEADERBOARD") == 0) return srch_board(&registry, pairs, out);
    return met_report(&registry, pairs, out);
}

int main(void) {
    char line[MAX_LINE + 16];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        if (blank_line(line)) {
            continue;
        }
        OutLines out;
        out_reset(&out);
        const char *error = NULL;
        TokenList tokens;
        Pairs pairs;
        error = lex_split(line, &tokens);
        if (error == NULL && tokens.count == 0) {
            continue;
        }
        char command[TOKEN_LEN];
        if (error == NULL) {
            snprintf(command, sizeof(command), "%s", tokens.item[0]);
            for (size_t i = 0; command[i] != '\0'; ++i) {
                command[i] = (char)toupper((unsigned char)command[i]);
            }
            if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
                break;
            }
            if (!known_command(command)) {
                error = "SYNTAX";
            } else {
                TokenList rest;
                rest.count = tokens.count - 1;
                for (int i = 1; i < tokens.count; ++i) {
                    snprintf(rest.item[i - 1], TOKEN_LEN, "%s", tokens.item[i]);
                }
                error = lex_parse_pairs(&rest, &pairs);
                if (error == NULL) {
                    error = dispatch(command, &pairs, &out);
                }
            }
        }
        if (error != NULL) {
            printf("ERR %s\n", error);
        } else {
            for (int i = 0; i < out.count; ++i) {
                printf("%s\n", out.line[i]);
            }
        }
    }
    return 0;
}
