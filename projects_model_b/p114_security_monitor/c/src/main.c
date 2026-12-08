#include "common.h"

static StatusCode main_inspect(Registry *registry, Journal *journal, const PairList *pairs) {
    const char *allowed[] = {"id"};
    StatusCode status = lex_require(pairs, allowed, 1, allowed, 1);
    if (status != ST_OK) {
        return status;
    }
    Node *node = reg_get(registry, lex_find(pairs, "id"));
    if (node == NULL) {
        return ST_NOT_FOUND;
    }
    char buffer[256];
    met_format_node(node, journal->version, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    return ST_OK;
}

static StatusCode main_dispatch(const char *line, char command[32], Registry *registry,
                                Journal *journal, const PairList *pairs) {
    if (strcmp(command, "REGISTER") == 0) {
        return ops_register(registry, journal, pairs);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(registry, journal, pairs);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(registry, journal, pairs);
    }
    if (strcmp(command, "INSPECT") == 0) {
        return main_inspect(registry, journal, pairs);
    }
    if (strcmp(command, "FILTER") == 0) {
        return srch_run(registry, pairs);
    }
    if (strcmp(command, "REPORT") == 0) {
        StatusCode status = lex_require(pairs, NULL, 0, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        Node all[MAX_NODES];
        int count = reg_copy(registry, all, MAX_NODES);
        met_report(all, count, journal->version);
        return ST_OK;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, pairs);
    }
    (void)line;
    return ST_UNKNOWN_CMD;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char command[32];
        PairList pairs;
        StatusCode status = lex_command(line, command);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        if (command[0] == '\0') {
            continue;
        }
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        status = lex_pairs(line, &pairs);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
            continue;
        }
        status = main_dispatch(line, command, &registry, &journal, &pairs);
        if (status != ST_OK) {
            printf("ERR %s\n", lex_status_name(status));
        }
    }
    jrn_dispose(&journal);
    return 0;
}
