/* Command router and line-oriented stdin-to-stdout campaign loop. */
#include "common.h"

static void print_result(const Result *result) {
    if (result->ok) {
        printf("%s\n", result->text);
    } else {
        printf("ERR %s\n", result->error);
    }
}

int main(void) {
    World world;
    Registry registry;
    Journal journal;
    OpsEngine operations;
    char raw[WC_LINE_MAX];
    memset(&world, 0, sizeof world);
    reg_init(&registry);
    jrn_init(&journal, 32);
    ops_engine_init(&operations, &world, &registry, &journal);
    while (fgets(raw, sizeof raw, stdin) != NULL) {
        Parsed parsed;
        Result result;
        if (!lex_parse_line(raw, &parsed)) {
            continue;
        }
        if (parsed.error[0] != '\0') {
            printf("ERR %s\n", parsed.error);
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            printf("BYE\n");
            break;
        }
        memset(&result, 0, sizeof result);
        if (strcmp(parsed.command, "INIT") == 0) {
            ops_init(&operations, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.command, "DEPLOY") == 0) {
            ops_deploy(&operations, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.command, "ORDER") == 0) {
            ops_order(&operations, &parsed, &result);
            print_result(&result);
        } else if (strcmp(parsed.command, "ROLLBACK") == 0) {
            jrn_rollback(&journal, &parsed, &world, &registry, &result);
            print_result(&result);
        } else if (strcmp(parsed.command, "FRONT") == 0) {
            Unit *selected[SELECT_MAX];
            int count = 0;
            char error[24];
            if (!world.initialized) {
                printf("ERR NO_INIT\n");
                continue;
            }
            srch_select(&registry, &parsed, selected, &count, error);
            if (error[0] != '\0') {
                printf("ERR %s\n", error);
                continue;
            }
            for (int index = 0; index < count; index += 1) {
                char line[OUT_MAX];
                dom_render_unit(selected[index], line, sizeof line);
                printf("%s\n", line);
            }
            printf("OK FRONT count=%d\n", count);
        } else if (strcmp(parsed.command, "REPORT") == 0) {
            if (!world.initialized) {
                printf("ERR NO_INIT\n");
                continue;
            }
            if (lex_require_keys(&parsed, NULL, 0, NULL, 0) != NULL) {
                printf("ERR SYNTAX\n");
                continue;
            }
            char line[OUT_MAX];
            met_render(&world, &registry, line, sizeof line);
            printf("%s\n", line);
        } else {
            printf("ERR SYNTAX\n");
        }
    }
    jrn_free(&journal);
    reg_free(&registry);
    return 0;
}
