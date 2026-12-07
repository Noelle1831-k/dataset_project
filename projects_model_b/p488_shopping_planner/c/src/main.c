#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    TextBuffer output;
    char line[4096];
    reg_init(&registry);
    jrn_init(&journal);
    met_buf_init(&output);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        Lexed lexed;
        StatusCode status = lex_line(line, &lexed);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
            continue;
        }
        if (lexed.empty) {
            continue;
        }
        if (strcmp(lexed.command, "EXIT") == 0 ||
            strcmp(lexed.command, "QUIT") == 0) {
            if (lexed.fields.count != 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        met_buf_reset(&output);
        if (strcmp(lexed.command, "ADD") == 0) {
            status = ops_add(&registry, &journal, &lexed.fields, &output);
        } else if (strcmp(lexed.command, "UPDATE") == 0) {
            status = ops_update(&registry, &journal, &lexed.fields, &output);
        } else if (strcmp(lexed.command, "REMOVE") == 0) {
            status = ops_remove(&registry, &journal, &lexed.fields, &output);
        } else if (strcmp(lexed.command, "PLAN") == 0) {
            status = ops_plan(&registry, &lexed.fields, &output);
        } else if (strcmp(lexed.command, "FILTER") == 0) {
            status = ops_filter(&registry, &lexed.fields, &output);
        } else if (strcmp(lexed.command, "REPORT") == 0) {
            status = ops_report(&registry, &output);
        } else if (strcmp(lexed.command, "ROLLBACK") == 0) {
            status = ops_rollback(&registry, &journal, &lexed.fields, &output);
        } else {
            status = ST_COMMAND;
        }
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
        } else if (output.data != NULL) {
            fputs(output.data, stdout);
        }
    }
    met_buf_free(&output);
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
