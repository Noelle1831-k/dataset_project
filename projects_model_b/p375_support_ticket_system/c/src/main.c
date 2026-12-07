#include "common.h"

static char *trim_line(char *line) {
    char *begin = line;
    char *end;
    while (*begin != '\0' && isspace((unsigned char)*begin)) {
        ++begin;
    }
    end = begin + strlen(begin);
    while (end > begin && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    return begin;
}

static void dispatch(OperationEngine *engine, const Command *command) {
    if (strcmp(command->name, "REGISTER") == 0) {
        ops_register(engine, &command->args);
    } else if (strcmp(command->name, "UPDATE") == 0) {
        ops_update(engine, &command->args);
    } else if (strcmp(command->name, "REMOVE") == 0) {
        ops_remove(engine, &command->args);
    } else if (strcmp(command->name, "ROLLBACK") == 0) {
        ops_rollback(engine, &command->args);
    } else if (strcmp(command->name, "INSPECT") == 0) {
        ops_inspect(engine, &command->args);
    } else if (strcmp(command->name, "FILTER") == 0) {
        srch_filter(engine->registry, &command->args);
    } else if (strcmp(command->name, "LEADERBOARD") == 0) {
        srch_leaderboard(engine->registry, &command->args);
    } else {
        met_error(ST_COMMAND);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    Command command;
    char line[8192];
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *text = trim_line(line);
        if (*text == '\0') {
            continue;
        }
        lex_parse(text, &command);
        if (strcmp(command.error, "EMPTY") == 0) {
            continue;
        }
        if (strcmp(command.name, "EXIT") == 0 || strcmp(command.name, "QUIT") == 0) {
            break;
        }
        if (!command.ok) {
            met_error(strcmp(command.error, "COMMAND") == 0 ? ST_COMMAND : ST_SYNTAX);
            continue;
        }
        dispatch(&engine, &command);
    }
    return 0;
}
