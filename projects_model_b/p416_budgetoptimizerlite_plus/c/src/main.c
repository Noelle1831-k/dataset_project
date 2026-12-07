#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", st_code(status));
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    OperationEngine engine = {&registry, &journal};
    char raw[4096];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        ParsedLine parsed;
        bool present = false;
        StatusCode status = lex_parse(raw, &parsed, &present);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (!present) continue;
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            status = lex_require(&parsed, NULL, 0, NULL, 0);
            if (status != ST_OK) {
                print_error(status);
                continue;
            }
            break;
        }
        LineBuffer output;
        lb_init(&output);
        if (strcmp(parsed.command, "REGISTER") == 0) {
            status = ops_register(&engine, &parsed, &output);
        } else if (strcmp(parsed.command, "RECORD") == 0) {
            status = ops_record(&engine, &parsed, &output);
        } else if (strcmp(parsed.command, "UPDATE") == 0) {
            status = ops_update(&engine, &parsed, &output);
        } else if (strcmp(parsed.command, "REMOVE") == 0) {
            status = ops_remove(&engine, &parsed, &output);
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            status = ops_report(&engine, &parsed, &output);
        } else if (strcmp(parsed.command, "RANK") == 0) {
            status = ops_rank(&engine, &parsed, &output);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &parsed, &output);
        } else {
            status = ST_SYNTAX;
        }
        if (status == ST_OK) {
            for (size_t index = 0; index < output.count; index++) {
                printf("%s\n", output.lines[index]);
            }
        } else {
            print_error(status);
        }
        lb_free(&output);
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
