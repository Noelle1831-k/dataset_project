#include "common.h"

static StatusCode dispatch(const char *command, const Args *args, Engine *engine,
                           Output *out, bool *stop) {
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "CREATE") == 0) return ops_create(engine, args, out);
    if (strcmp(command, "TRAIN") == 0) return ops_train(engine, args, out);
    if (strcmp(command, "EQUIP") == 0) return ops_equip(engine, args, out);
    if (strcmp(command, "REMOVE") == 0) return ops_remove(engine, args, out);
    if (strcmp(command, "ROLLBACK") == 0) return ops_rollback(engine, args, out);
    if (strcmp(command, "INSPECT") == 0) return ops_inspect(engine, args, out);
    if (strcmp(command, "REPORT") == 0) return srch_report(engine->registry, args, out);
    snprintf(engine->detail, sizeof(engine->detail), "cmd=%s", command);
    return ST_UNKNOWN;
}

static void print_status(StatusCode status, const char *detail) {
    printf("ERR %s", status_name(status));
    if (detail[0] != '\0') printf(" %s", detail);
    printf("\n");
}

int main(void) {
    Registry registry;
    Journal journal;
    Engine engine;
    Output out;
    reg_init(&registry);
    jrn_init(&journal, &registry);
    engine.registry = &registry;
    engine.journal = &journal;
    engine.detail[0] = '\0';
    char line[WORK_MAX + 2];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[ARG_KEY];
        Args args;
        out.count = 0;
        StatusCode parsed = lex_parse(line, command, sizeof(command), &args);
        if (parsed != ST_OK) {
            print_status(parsed, "");
            continue;
        }
        if (command[0] == '\0') continue;
        engine.detail[0] = '\0';
        bool stop = false;
        StatusCode status = dispatch(command, &args, &engine, &out, &stop);
        if (status != ST_OK) {
            print_status(status, engine.detail);
            continue;
        }
        for (int index = 0; index < out.count; ++index) printf("%s\n", out.lines[index]);
        if (stop) break;
    }
    jrn_free(&journal);
    return 0;
}
