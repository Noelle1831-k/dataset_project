#include "common.h"

static void emit(StatusCode status, char lines[][LINE_CAP], int *count) {
    snprintf(lines[*count], LINE_CAP, "ERR %s", st_name(status));
    (*count)++;
}

int main(void) {
    Engine engine;
    if (ops_init(&engine) < 0) {
        return 1;
    }
    char input[1024];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        char command[32];
        FieldMap fields;
        StatusCode status = lex_parse(input, command, sizeof(command), &fields);
        char lines[OUT_CAP][LINE_CAP];
        int line_count = 0;
        bool stop = false;
        if (status != ST_OK) {
            emit(ST_BAD_ARG, lines, &line_count);
        } else if (command[0] == '\0') {
            continue;
        } else if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0 ||
                   strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0) {
            char message[LINE_CAP];
            if (strcmp(command, "REGISTER") == 0) {
                status = ops_register(&engine, &fields, message, sizeof(message));
            } else if (strcmp(command, "UPDATE") == 0) {
                status = ops_update(&engine, &fields, message, sizeof(message));
            } else if (strcmp(command, "REMOVE") == 0) {
                status = ops_remove(&engine, &fields, message, sizeof(message));
            } else {
                status = ops_rollback(&engine, &fields, message, sizeof(message));
            }
            if (status == ST_OK) {
                snprintf(lines[0], LINE_CAP, "%s", message);
                line_count = 1;
            } else {
                emit(status, lines, &line_count);
            }
        } else if (strcmp(command, "SEARCH") == 0) {
            int capacity = reg_count(&engine.registry);
            CultureItem *rows = malloc((size_t)(capacity > 0 ? capacity : 1) * sizeof(CultureItem));
            int matched = 0;
            int shown = 0;
            if (rows == NULL) {
                emit(ST_EMPTY, lines, &line_count);
            } else {
                status = srch_run(&engine.registry, &fields, rows, capacity, &matched, &shown);
                if (status == ST_OK) {
                    met_render_search(rows, shown, matched, lines, OUT_CAP, &line_count);
                } else {
                    emit(status, lines, &line_count);
                }
                free(rows);
            }
        } else if (strcmp(command, "REPORT") == 0) {
            status = met_report(&engine.registry, &fields, lines, OUT_CAP, &line_count);
            if (status != ST_OK) {
                line_count = 0;
                emit(status, lines, &line_count);
            }
        } else if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (fields.count != 0) {
                emit(ST_BAD_ARG, lines, &line_count);
            } else {
                stop = true;
            }
        } else {
            snprintf(lines[0], LINE_CAP, "ERR UNKNOWN");
            line_count = 1;
        }
        for (int index = 0; index < line_count; index++) {
            printf("%s\n", lines[index]);
        }
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
