#include "common.h"

static StatusCode execute_command(const Command *command, OperationEngine *engine,
                                  const Registry *registry, Outcome *out) {
    if (strcmp(command->name, "REGISTER") == 0) return ops_register(engine, command, out);
    if (strcmp(command->name, "UPDATE") == 0) return ops_update(engine, command, out);
    if (strcmp(command->name, "REMOVE") == 0) return ops_remove(engine, command, out);
    if (strcmp(command->name, "ROLLBACK") == 0) return ops_rollback(engine, command, out);
    if (strcmp(command->name, "FILTER") == 0) return srch_filter(registry, command, out);
    if (strcmp(command->name, "LEADERBOARD") == 0) {
        return srch_leaderboard(registry, command, out);
    }
    if (strcmp(command->name, "REPORT") == 0) return met_report(registry, out);
    if (strcmp(command->name, "EXIT") == 0 || strcmp(command->name, "QUIT") == 0) {
        out->stop = true;
        return ST_OK;
    }
    return ST_SYNTAX;
}

static void print_outcome(const Outcome *out) {
    int index = 0;
    for (index = 0; index < out->count; ++index) {
        printf("%s\n", out->lines[index]);
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char line[QL_INPUT];
    bool stop = false;
    if (!reg_init(&registry)) return 1;
    if (!jrn_init(&journal)) {
        reg_free(&registry);
        return 1;
    }
    ops_init(&engine, &registry, &journal);
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        Command command;
        Outcome out;
        StatusCode status = ST_OK;
        if (strspn(line, " \t\r\n") == strlen(line)) continue;
        out_init(&out);
        status = lex_tokenize(line, &command);
        if (status == ST_OK) {
            status = execute_command(&command, &engine, &registry, &out);
        }
        if (status != ST_OK) {
            char error_line[QL_LINE];
            out_init(&out);
            snprintf(error_line, sizeof(error_line), "ERR %s", lex_status_code(status));
            out_push(&out, error_line);
        }
        print_outcome(&out);
        stop = out.stop;
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
