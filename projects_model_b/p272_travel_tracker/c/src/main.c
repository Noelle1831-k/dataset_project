#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_code(status));
}

static int dispatch(OperationEngine *engine, const Command *command) {
    char message[256];
    char metric[16];
    char report[256];
    char line[256];
    Trip items[REGISTRY_CAP];
    Trip rows[REGISTRY_CAP];
    int item_count;
    int row_count;
    int i;
    StatusCode status;
    if (strcmp(command->name, "EXIT") == 0 || strcmp(command->name, "QUIT") == 0) {
        printf("BYE\n");
        return 1;
    }
    if (strcmp(command->name, "ADD") == 0) {
        status = ops_add(engine, command, message, sizeof(message));
    } else if (strcmp(command->name, "UPDATE") == 0) {
        status = ops_update(engine, command, message, sizeof(message));
    } else if (strcmp(command->name, "REMOVE") == 0) {
        status = ops_remove(engine, command, message, sizeof(message));
    } else if (strcmp(command->name, "ROLLBACK") == 0) {
        status = ops_rollback(engine, command, message, sizeof(message));
    } else if (strcmp(command->name, "FILTER") == 0) {
        item_count = reg_all(engine->registry, items);
        status = srch_filter(items, item_count, command->fields, command->count, rows, &row_count);
        if (status == ST_OK) {
            printf("FILTER count=%d\n", row_count);
            for (i = 0; i < row_count; i++) {
                met_render_row(&rows[i], line, sizeof(line));
                printf("%s\n", line);
            }
            return 0;
        }
        print_error(status);
        return 0;
    } else if (strcmp(command->name, "LEADERBOARD") == 0) {
        item_count = reg_all(engine->registry, items);
        status = srch_leaderboard(items, item_count, command->fields, command->count,
                                  metric, sizeof(metric), rows, &row_count);
        if (status == ST_OK) {
            printf("LEADERBOARD key=%s count=%d\n", metric, row_count);
            for (i = 0; i < row_count; i++) {
                met_render_rank(i + 1, &rows[i], metric, line, sizeof(line));
                printf("%s\n", line);
            }
            return 0;
        }
        print_error(status);
        return 0;
    } else if (strcmp(command->name, "REPORT") == 0) {
        item_count = reg_all(engine->registry, items);
        status = met_report(items, item_count, command->fields, command->count, report, sizeof(report));
        if (status == ST_OK) printf("%s\n", report);
        else print_error(status);
        return 0;
    } else {
        status = ST_BAD_CMD;
    }
    if (status == ST_OK) printf("%s\n", message);
    else print_error(status);
    return 0;
}

int main(void) {
    char line[LINE_CAP];
    Command command;
    Registry registry;
    Journal journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (!lex_parse_line(line, &command)) continue;
        if (command.error != ST_OK) {
            print_error(command.error);
            continue;
        }
        if (dispatch(&engine, &command)) break;
    }
    return 0;
}
