#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char input[2048];
    while (fgets(input, sizeof(input), stdin) != NULL) {
        Parsed parsed;
        memset(&parsed, 0, sizeof(parsed));
        StatusCode status = lex_parse_line(input, &parsed);
        if (parsed.command[0] == '\0') {
            continue;
        }
        if (parsed.error[0] != '\0') {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        Result result;
        memset(&result, 0, sizeof(result));
        result.ok = true;
        bool stop = false;
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.arg_count == 0) {
                stop = true;
            } else {
                res_fail(&result, "ARG");
                stop = true;
            }
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            if (parsed.arg_count != 0) {
                res_fail(&result, "ARG");
            } else {
                status = met_evaluate(&registry, &result);
            }
        } else if (strcmp(parsed.command, "FILTER") == 0) {
            status = srch_filter(&registry, &parsed, &result);
        } else if (strcmp(parsed.command, "REGISTER") == 0) {
            status = ops_register(&registry, &journal, &parsed, &result);
        } else if (strcmp(parsed.command, "UPDATE") == 0) {
            status = ops_update(&registry, &journal, &parsed, &result);
        } else if (strcmp(parsed.command, "FINALIZE") == 0) {
            status = ops_finalize(&registry, &journal, &parsed, &result);
        } else if (strcmp(parsed.command, "REMOVE") == 0) {
            status = ops_remove(&registry, &journal, &parsed, &result);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            status = ops_rollback(&registry, &journal, &parsed, &result);
        } else {
            res_fail(&result, "COMMAND");
            status = ST_COMMAND;
        }
        (void)status;
        for (int index = 0; index < result.count; index++) {
            printf("%s\n", result.lines[index]);
        }
        if (stop) {
            break;
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
