#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_name(status));
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char raw[SB_MAX_LINE + 2];
    reg_init(&registry);
    jrn_init(&journal);
    ops_init(&engine, &registry, &journal);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        ParsedLine line;
        OutputBlock block;
        StatusCode status = lex_parse_line(raw, &line);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (line.blank) continue;
        if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) {
            if (line.arg_count > 0) {
                print_error(ST_SYNTAX);
                continue;
            }
            break;
        }
        block.count = 0;
        if (strcmp(line.command, "REGISTER") == 0) {
            status = ops_register(&engine, &line, block.lines[0], SB_OUT_CAP);
            block.count = 1;
        } else if (strcmp(line.command, "UPDATE") == 0) {
            status = ops_update(&engine, &line, block.lines[0], SB_OUT_CAP);
            block.count = 1;
        } else if (strcmp(line.command, "REMOVE") == 0) {
            status = ops_remove(&engine, &line, block.lines[0], SB_OUT_CAP);
            block.count = 1;
        } else if (strcmp(line.command, "MENTOR") == 0) {
            status = ops_mentor(&engine, &line, block.lines[0], SB_OUT_CAP);
            block.count = 1;
        } else if (strcmp(line.command, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &line, block.lines[0], SB_OUT_CAP);
            block.count = 1;
        } else if (strcmp(line.command, "SEARCH") == 0) {
            srch_run(&registry, &line, &block);
            status = ST_OK;
        } else if (strcmp(line.command, "REPORT") == 0) {
            if (line.arg_count > 0) {
                status = ST_SYNTAX;
            } else {
                met_render_report(&registry, &block);
                status = ST_OK;
            }
        } else {
            status = ST_UNKNOWN;
        }
        if (status != ST_OK) {
            print_error(status);
        } else {
            for (int i = 0; i < block.count; ++i) {
                printf("%s\n", block.lines[i]);
            }
        }
    }
    jrn_free(&journal);
    return 0;
}
