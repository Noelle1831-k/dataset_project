#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_name(status));
}

int main(void) {
    Engine engine;
    ops_init(&engine);
    char raw[8192];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char work[8192];
        strcpy(work, raw);
        char command[24];
        FieldMap fields;
        StatusCode status = lex_parse_line(work, command, &fields);
        if (status != ST_OK) { print_error(status); continue; }
        if (command[0] == '\0') continue;
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (fields.count != 0) { print_error(ST_BAD_ARG); continue; }
            break;
        } else if (strcmp(command, "GRID") == 0) {
            Grid grid;
            status = ops_set_grid(&engine, &fields, &grid);
            if (status == ST_OK)
                printf("OK GRID cols=%" PRId64 " rows=%" PRId64 " cell=%" PRId64
                       " gap=%" PRId64 "\n", grid.cols, grid.rows, grid.cell, grid.gap);
            else print_error(status);
        } else if (strcmp(command, "ADD") == 0) {
            char id[17];
            status = ops_add(&engine, &fields, id);
            if (status == ST_OK) printf("OK ADD id=%s\n", id);
            else print_error(status);
        } else if (strcmp(command, "UPDATE") == 0) {
            char id[17];
            status = ops_update(&engine, &fields, id);
            if (status == ST_OK) printf("OK UPDATE id=%s\n", id);
            else print_error(status);
        } else if (strcmp(command, "REMOVE") == 0) {
            char id[17];
            status = ops_remove(&engine, &fields, id);
            if (status == ST_OK) printf("OK REMOVE id=%s\n", id);
            else print_error(status);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            int64_t applied = 0, depth = 0;
            status = ops_rollback(&engine, &fields, &applied, &depth);
            if (status == ST_OK) {
                char text[96];
                met_format_rollback(applied, depth, text, sizeof(text));
                printf("%s\n", text);
            } else print_error(status);
        } else if (strcmp(command, "FILTER") == 0) {
            Element *matches = NULL;
            size_t count = 0;
            status = srch_query(&engine.reg, &fields, &matches, &count);
            if (status != ST_OK) { print_error(status); continue; }
            if (count == 0) printf("NONE\n");
            for (size_t i = 0; i < count; ++i) {
                char text[512];
                met_format_element(&matches[i], text, sizeof(text));
                printf("%s\n", text);
            }
            free(matches);
        } else if (strcmp(command, "STATS") == 0) {
            if (fields.count != 0) { print_error(ST_BAD_ARG); continue; }
            status = met_stats(&engine.reg, &engine.grid, stdout);
            if (status != ST_OK) print_error(status);
        } else {
            print_error(ST_UNKNOWN);
        }
    }
    ops_destroy(&engine);
    return 0;
}
