#include "common.h"

static StatusCode tb_dispatch(CommandLine *command, Registry *registry,
                              Journal *journal, bool *stop) {
    if (strcmp(command->verb, "EXIT") == 0 ||
        strcmp(command->verb, "QUIT") == 0) {
        if (command->argc != 0) {
            return ST_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command->verb, "REGISTER") == 0) {
        return ops_register(registry, journal, command);
    }
    if (strcmp(command->verb, "RECRUIT") == 0) {
        return ops_recruit(registry, journal, command);
    }
    if (strcmp(command->verb, "TRAIN") == 0) {
        return ops_train(registry, journal, command);
    }
    if (strcmp(command->verb, "MATCH") == 0) {
        return ops_match(registry, journal, command);
    }
    if (strcmp(command->verb, "FILTER") == 0) {
        return srch_filter(registry, command);
    }
    if (strcmp(command->verb, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, command);
    }
    if (strcmp(command->verb, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, command);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry *registry = (Registry *)calloc(1, sizeof(Registry));
    Journal *journal = (Journal *)calloc(1, sizeof(Journal));
    if (registry == NULL || journal == NULL) {
        free(registry);
        free(journal);
        return 1;
    }
    char line[TB_LINE_CAP];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        CommandLine command;
        StatusCode status = lex_line(line, &command);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
            continue;
        }
        if (command.verb[0] == '\0') {
            continue;
        }
        bool stop = false;
        status = tb_dispatch(&command, registry, journal, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_code(status));
        }
        if (stop) {
            break;
        }
    }
    free(registry);
    free(journal);
    return 0;
}
