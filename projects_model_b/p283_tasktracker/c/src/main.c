#include "common.h"

static void emit(StatusCode status, const char *text) {
    if (status == ST_OK) {
        printf("%s\n", text);
    } else {
        printf("ERR %s\n", st_code(status));
    }
}

int main(void) {
    Registry registry;
    Journal journal;
    Ops ops;
    char line[8192];
    char *tokens[TOKEN_LIMIT];
    reg_init(&registry);
    jrn_init(&journal);
    ops.registry = &registry;
    ops.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int count = lex_split(line, tokens, TOKEN_LIMIT);
        const char *command;
        if (count <= 0) {
            continue;
        }
        command = tokens[0];
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            break;
        }
        if (strcmp(command, "REGISTER") == 0) {
            char out[128] = "";
            emit(ops_register(&ops, &tokens[1], (size_t)(count - 1), out,
                              sizeof(out)), out);
        } else if (strcmp(command, "UPDATE") == 0) {
            char out[128] = "";
            if (count < 3) {
                emit(ST_BAD_ARG, out);
            } else {
                emit(ops_update(&ops, tokens[1], &tokens[2],
                                (size_t)(count - 2), out, sizeof(out)), out);
            }
        } else if (strcmp(command, "REMOVE") == 0) {
            char out[128] = "";
            if (count != 2) {
                emit(ST_BAD_ARG, out);
            } else {
                emit(ops_remove(&ops, tokens[1], out, sizeof(out)), out);
            }
        } else if (strcmp(command, "ROLLBACK") == 0) {
            if (count != 2) {
                emit(ST_BAD_ARG, NULL);
            } else {
                int64_t amount = 0;
                StatusCode status = lex_parse_uint(tokens[1], 1, 1000, &amount);
                char out[128] = "";
                if (status != ST_OK) {
                    emit(status, out);
                } else {
                    emit(ops_rollback(&ops, amount, out, sizeof(out)), out);
                }
            }
        } else if (strcmp(command, "FILTER") == 0) {
            Filter filter;
            Task *items = NULL;
            size_t selected;
            size_t index;
            StatusCode status = srch_parse_filter(&tokens[1],
                                                   (size_t)(count - 1),
                                                   &filter);
            if (status != ST_OK) {
                emit(status, NULL);
                continue;
            }
            selected = srch_filter(&registry, &filter, &items);
            printf("OK FILTER %zu\n", selected);
            for (index = 0; index < selected; ++index) {
                char out[256];
                met_render_task(&items[index], out, sizeof(out));
                printf("%s\n", out);
            }
            free(items);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            if (count != 2) {
                emit(ST_BAD_ARG, NULL);
            } else {
                int64_t limit = 0;
                StatusCode status = lex_parse_uint(tokens[1], 1, 100, &limit);
                if (status != ST_OK) {
                    emit(status, NULL);
                } else {
                    Task *items = NULL;
                    size_t ranked = srch_rank(&registry, limit, &items);
                    size_t index;
                    printf("OK RANK %zu\n", ranked);
                    for (index = 0; index < ranked; ++index) {
                        char out[192];
                        met_render_rank((int64_t)(index + 1), &items[index],
                                        out, sizeof(out));
                        printf("%s\n", out);
                    }
                    free(items);
                }
            }
        } else if (strcmp(command, "REPORT") == 0) {
            if (count != 1) {
                emit(ST_BAD_ARG, NULL);
            } else {
                char out[512];
                met_render_report(&registry, out, sizeof(out));
                printf("%s\n", out);
            }
        } else {
            emit(ST_UNKNOWN, NULL);
        }
    }
    jrn_free(&journal);
    reg_clear(&registry);
    return 0;
}
