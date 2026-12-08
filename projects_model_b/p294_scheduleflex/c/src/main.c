#include "common.h"

static bool run_mutation(Engine *engine, const ParsedLine *line, char error[ERROR_SIZE],
                         char output[160]) {
    if (strcmp(line->command, "REGISTER") == 0) {
        return ops_register(engine, line, error, output);
    }
    if (strcmp(line->command, "UPDATE") == 0) {
        return ops_update(engine, line, error, output);
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        return ops_remove(engine, line, error, output);
    }
    if (strcmp(line->command, "WINDOW") == 0) {
        return ops_window(engine, line, error, output);
    }
    if (strcmp(line->command, "SCHEDULE") == 0) {
        return ops_schedule(engine, line, error, output);
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        return ops_rollback(engine, line, error, output);
    }
    strcpy(error, "UNKNOWN");
    return false;
}

int main(void) {
    Engine engine;
    char line[1024];
    bool stop = false;
    ops_init(&engine);
    while (!stop && fgets(line, sizeof(line), stdin) != NULL) {
        ParsedLine parsed;
        char error[ERROR_SIZE] = "";
        char output[160];
        if (!lex_parse(line, &parsed, error)) {
            printf("ERR %s\n", error);
            continue;
        }
        if (parsed.blank) {
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        if (strcmp(parsed.command, "FILTER") == 0) {
            FilterSpec spec;
            TaskList selected;
            size_t index;
            if (!srch_build_filter(&parsed, &spec, error)) {
                printf("ERR %s\n", error);
                continue;
            }
            if (!srch_apply(&engine.repo, &spec, &selected)) {
                printf("ERR SYNTAX\n");
                continue;
            }
            if (selected.count == 0) {
                printf("NONE\n");
            } else {
                for (index = 0; index < selected.count; index++) {
                    met_format_task(&selected.tasks[index], output);
                    printf("%s\n", output);
                }
            }
            task_list_free(&selected);
            continue;
        }
        if (strcmp(parsed.command, "REPORT") == 0) {
            if (parsed.nargs != 0) {
                printf("ERR SYNTAX\n");
            } else {
                met_report(&engine.repo, output);
                printf("%s\n", output);
            }
            continue;
        }
        if (run_mutation(&engine, &parsed, error, output)) {
            printf("%s\n", output);
        } else {
            printf("ERR %s\n", error);
        }
    }
    ops_free(&engine);
    return 0;
}
