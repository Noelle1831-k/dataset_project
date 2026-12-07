#include "common.h"

void route(State *state, Journal *journal, const char *command,
           char **tokens, int count) {
    if (strcmp(command, "INIT") == 0) {
        ops_init(state, journal, tokens, count);
    } else if (strcmp(command, "ROLE") == 0) {
        ops_role(state, journal, tokens, count);
    } else if (strcmp(command, "ASSIGN") == 0) {
        ops_assign(state, journal, tokens, count);
    } else if (strcmp(command, "ADVANCE") == 0) {
        ops_advance(state, journal, tokens, count);
    } else if (strcmp(command, "UNDO") == 0) {
        ops_undo(state, journal, tokens, count);
    } else if (strcmp(command, "FILTER") == 0) {
        ops_filter(state, journal, tokens, count);
    } else if (strcmp(command, "REPORT") == 0) {
        ops_report(state, journal, tokens, count);
    } else {
        printf("ERR CMD\n");
    }
}

int main(void) {
    State state;
    Journal journal;
    char line[4096];
    char *tokens[16];
    char command[PA_MAX_TOKEN];
    reg_init(&state);
    jrn_init(&journal, PA_MAX_JOURNAL);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_tokenize(line, tokens, 16);
        if (count == 0) {
            continue;
        }
        if (count < 0) {
            printf("ERR CMD\n");
            continue;
        }
        lex_command(tokens, count, command, sizeof(command));
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        route(&state, &journal, command, tokens, count);
    }
    jrn_free(&journal);
    return 0;
}
