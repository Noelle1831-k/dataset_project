#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", lex_status_text(status));
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char line[SCHED_LINE];
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char tokens[SCHED_MAX_TOKENS][SCHED_MAX_TOKEN];
        char output[256];
        int token_count = lex_tokenize(line, tokens, SCHED_MAX_TOKENS);
        Args args;
        StatusCode status;
        if (token_count == 0) {
            continue;
        }
        status = lex_parse_args(tokens, 1, token_count, &args);
        if (status != ST_OK) {
            print_error(status);
            continue;
        }
        if (strcmp(tokens[0], "REGISTER") == 0) {
            status = ops_register(&engine, &args, output, sizeof(output));
            if (status == ST_OK) {
                printf("%s\n", output);
            } else {
                print_error(status);
            }
        } else if (strcmp(tokens[0], "UPDATE") == 0) {
            status = ops_update(&engine, &args, output, sizeof(output));
            if (status == ST_OK) {
                printf("%s\n", output);
            } else {
                print_error(status);
            }
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            status = ops_remove(&engine, &args, output, sizeof(output));
            if (status == ST_OK) {
                printf("%s\n", output);
            } else {
                print_error(status);
            }
        } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
            status = ops_rollback(&engine, &args, output, sizeof(output));
            if (status == ST_OK) {
                printf("%s\n", output);
            } else {
                print_error(status);
            }
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            Task selected[SCHED_MAX_TASKS];
            int selected_count = 0;
            int index;
            status = srch_filter(&registry, &args, selected, &selected_count);
            if (status == ST_OK) {
                for (index = 0; index < selected_count; ++index) {
                    met_task_line(output, sizeof(output), &selected[index]);
                    printf("%s\n", output);
                }
                printf("FILTER count=%d\n", selected_count);
            } else {
                print_error(status);
            }
        } else if (strcmp(tokens[0], "LEADERBOARD") == 0) {
            Task ranked[SCHED_MAX_TASKS];
            int ranked_count = 0;
            int index;
            int64_t k = 5;
            const char *const allowed[] = {"k"};
            status = lex_require(&args, allowed, 1, NULL, 0);
            if (status == ST_OK) {
                status = lex_decode_int(&args, "k", false, &k, NULL);
            }
            if (status == ST_OK && (k < 1 || k > 20)) {
                status = ST_DOMAIN;
            }
            if (status == ST_OK) {
                srch_leaderboard(&registry, k, ranked, &ranked_count);
                for (index = 0; index < ranked_count; ++index) {
                    met_rank_line(output, sizeof(output), (int64_t)(index + 1), &ranked[index]);
                    printf("%s\n", output);
                }
                printf("LEADERBOARD count=%d\n", ranked_count);
            } else {
                print_error(status);
            }
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            if (args.count != 0) {
                print_error(ST_ARG);
            } else {
                met_report_line(output, sizeof(output), &registry);
                printf("%s\n", output);
            }
        } else if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            if (args.count != 0) {
                print_error(ST_ARG);
            } else {
                break;
            }
        } else {
            print_error(ST_UNKNOWN);
        }
    }
    jrn_free(&journal);
    return 0;
}
