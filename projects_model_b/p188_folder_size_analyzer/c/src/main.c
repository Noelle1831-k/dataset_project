#include "common.h"

static bool command_known(const char *command) {
    static const char *const names[] = {
        "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
        "FILTER", "LEADERBOARD", "REPORT", "INSPECT"
    };
    int i;
    for (i = 0; i < 8; ++i) {
        if (strcmp(command, names[i]) == 0) {
            return true;
        }
    }
    return false;
}

static void handle_query(const char *command, const LineScan *scan,
                         OperationEngine *engine) {
    if (strcmp(command, "FILTER") == 0) {
        Folder rows[MAX_FOLDERS];
        StatusCode status = ST_OK;
        int n = srch_filter(engine->registry, scan, rows, MAX_FOLDERS, &status);
        if (status != ST_OK) {
            printf("%s\n", lex_status_text(status));
            return;
        }
        met_print_filter(rows, n, engine->registry);
        return;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        Ranked ranked[MAX_FOLDERS];
        StatusCode status = ST_OK;
        int64_t k = 0;
        int n = srch_leaderboard(engine->registry, scan, ranked,
                                 MAX_FOLDERS, &k, &status);
        if (status != ST_OK) {
            printf("%s\n", lex_status_text(status));
            return;
        }
        met_print_leaderboard(ranked, n, k);
        return;
    }
    if (strcmp(command, "REPORT") == 0) {
        static const char *const none[] = {NULL};
        StatusCode status = lex_require_keys(scan, none, 0, none, 0);
        if (status != ST_OK) {
            printf("%s\n", lex_status_text(status));
            return;
        }
        met_print_report(engine->registry);
        return;
    }
    {
        static const char *const required[] = {"id"};
        const Folder *folder;
        StatusCode status = lex_require_keys(scan, required, 1, NULL, 0);
        if (status != ST_OK) {
            printf("%s\n", lex_status_text(status));
            return;
        }
        if (!lex_valid_id(lex_arg(scan, "id")->value)) {
            printf("%s\n", lex_status_text(ST_BAD_ARG));
            return;
        }
        folder = reg_lookup_const(engine->registry, lex_arg(scan, "id")->value);
        if (folder == NULL) {
            printf("%s\n", lex_status_text(ST_NOT_FOUND));
            return;
        }
        met_print_inspect(folder, engine->registry);
    }
}

static void handle_mutation(const char *command, const LineScan *scan,
                            OperationEngine *engine) {
    char out[256];
    StatusCode status;
    if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(engine, scan, out, sizeof(out));
    } else if (strcmp(command, "UPDATE") == 0) {
        status = ops_update(engine, scan, out, sizeof(out));
    } else if (strcmp(command, "REMOVE") == 0) {
        status = ops_remove(engine, scan, out, sizeof(out));
    } else {
        status = ops_rollback(engine, scan, out, sizeof(out));
    }
    if (status != ST_OK) {
        printf("%s\n", lex_status_text(status));
        return;
    }
    printf("%s\n", out);
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char line[MAX_LINE];
    memset(&registry, 0, sizeof(registry));
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        LineScan scan;
        lex_scan_line(line, &scan);
        if (scan.command[0] == '\0') {
            continue;
        }
        if (strcmp(scan.command, "EXIT") == 0 ||
            strcmp(scan.command, "QUIT") == 0) {
            break;
        }
        if (!command_known(scan.command)) {
            printf("%s\n", lex_status_text(ST_UNKNOWN));
            continue;
        }
        if (scan.status != ST_OK) {
            printf("%s\n", lex_status_text(scan.status));
            continue;
        }
        if (strcmp(scan.command, "FILTER") == 0 ||
            strcmp(scan.command, "LEADERBOARD") == 0 ||
            strcmp(scan.command, "REPORT") == 0 ||
            strcmp(scan.command, "INSPECT") == 0) {
            handle_query(scan.command, &scan, &engine);
        } else {
            handle_mutation(scan.command, &scan, &engine);
        }
    }
    return 0;
}
