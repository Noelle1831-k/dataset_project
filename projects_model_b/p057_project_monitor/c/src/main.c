#include "common.h"

static void make_args(const TokenList *tokens, TokenList *args) {
    args->count = tokens->count - 1;
    for (int index = 1; index < tokens->count; index++) {
        memcpy(args->items[index - 1], tokens->items[index], TOKEN_MAX);
    }
}

static bool is_exit_command(const char *command) {
    return strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0;
}

int main(void) {
    Registry registry;
    Journal journal;
    registry.count = 0;
    jrn_init(&journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        const char *err = NULL;
        if (!lex_split(line, &tokens, &err)) {
            printf("ERR %s\n", err);
            continue;
        }
        if (tokens.count == 0) {
            continue;
        }
        char command[32];
        size_t length = strlen(tokens.items[0]);
        if (length >= sizeof(command)) {
            printf("ERR SYNTAX\n");
            continue;
        }
        for (size_t index = 0; index <= length; index++) {
            command[index] = (char)toupper((unsigned char)tokens.items[0][index]);
        }
        TokenList args;
        make_args(&tokens, &args);
        if (is_exit_command(command)) {
            if (args.count != 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        bool ok = false;
        if (strcmp(command, "REGISTER") == 0) {
            ok = ops_register(&registry, &journal, &args, &err);
        } else if (strcmp(command, "UPDATE") == 0) {
            ok = ops_update(&registry, &journal, &args, &err);
        } else if (strcmp(command, "REMOVE") == 0) {
            ok = ops_remove(&registry, &journal, &args, &err);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            ok = ops_rollback(&registry, &journal, &args, &err);
        } else if (strcmp(command, "FILTER") == 0) {
            FilterSpec spec;
            ok = srch_parse_filter(&args, &spec, &err);
            if (ok) {
                Project results[REG_MAX];
                int count = srch_filter(&registry, &spec, results, REG_MAX);
                printf("OK FILTER count=%d\n", count);
                for (int index = 0; index < count; index++) {
                    met_print_project(&results[index]);
                }
            }
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            if (args.count != 2) {
                err = "SYNTAX";
            } else {
                char metric[32];
                int64_t top;
                const char *choices[] = {"progress", "spend", "risk"};
                ok = lex_enum(args.items[0], choices, 3, metric, &err) &&
                     lex_int(args.items[1], 1, 100, &top, &err);
                if (ok) {
                    Project results[REG_MAX];
                    int count = srch_leaderboard(&registry, metric, (int)top,
                                                 results, REG_MAX);
                    printf("OK LEADERBOARD metric=%s count=%d\n", metric, count);
                    for (int index = 0; index < count; index++) {
                        printf("RANK rank=%d id=%s value=%" PRId64 "\n",
                               index + 1, results[index].ident,
                               srch_metric_value(&results[index], metric));
                    }
                }
            }
        } else if (strcmp(command, "REPORT") == 0) {
            if (args.count != 0) {
                err = "SYNTAX";
            } else {
                met_print_report(&registry);
                ok = true;
            }
        } else {
            err = "UNKNOWN";
        }
        if (!ok && err != NULL) {
            printf("ERR %s\n", err);
        }
    }
    return 0;
}
