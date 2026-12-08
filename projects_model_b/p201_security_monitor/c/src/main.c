#include "common.h"

static void main_upper(char *text) {
    for (; *text != '\0'; text++) {
        *text = (char)toupper((unsigned char)*text);
    }
}

static void main_dispatch(OperationEngine *engine, const char *line, bool *stop) {
    static const char *const k_required[] = {"k"};
    char tokens[LEX_MAX_TOKENS][LEX_TOKEN_MAX];
    char ack[512];
    int count = 0;
    *stop = false;
    const char *error = lex_split(line, tokens, &count);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return;
    }
    if (count == 0) {
        return;
    }
    char name[32];
    snprintf(name, sizeof name, "%s", tokens[0]);
    main_upper(name);
    LexPairs pairs;
    error = lex_pairs(tokens + 1, count - 1, &pairs);
    if (error != NULL) {
        printf("ERR %s\n", error);
        return;
    }
    if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) {
        error = lex_require(&pairs, NULL, 0, NULL, 0);
        if (error == NULL) {
            *stop = true;
            return;
        }
    } else if (strcmp(name, "REGISTER") == 0) {
        error = ops_register(engine, &pairs, ack, sizeof ack);
        if (error == NULL) {
            printf("%s\n", ack);
        }
    } else if (strcmp(name, "UPDATE") == 0) {
        error = ops_update(engine, &pairs, ack, sizeof ack);
        if (error == NULL) {
            printf("%s\n", ack);
        }
    } else if (strcmp(name, "REMOVE") == 0) {
        error = ops_remove(engine, &pairs, ack, sizeof ack);
        if (error == NULL) {
            printf("%s\n", ack);
        }
    } else if (strcmp(name, "ROLLBACK") == 0) {
        error = ops_rollback(engine, &pairs, ack, sizeof ack);
        if (error == NULL) {
            printf("%s\n", ack);
        }
    } else if (strcmp(name, "FILTER") == 0) {
        FilterQuery query;
        int kept = 0;
        error = srch_parse_filter(&pairs, &query);
        if (error == NULL) {
            Flow *matched = srch_filter(engine->registry.items, reg_count(&engine->registry),
                                         &query, &kept);
            int shown = kept;
            if (query.has_limit && shown > (int)query.limit) {
                shown = (int)query.limit;
            }
            for (int index = 0; index < shown; index++) {
                met_render_flow(&matched[index], ack, sizeof ack);
                printf("%s\n", ack);
            }
            printf("TOTAL matched=%d shown=%d\n", kept, shown);
            free(matched);
        }
    } else if (strcmp(name, "LEADERBOARD") == 0) {
        int kept = 0;
        error = lex_require(&pairs, k_required, 1, NULL, 0);
        if (error == NULL) {
            int64_t limit = 0;
            error = lex_parse_int(lex_get(&pairs, "k"), 1, 100, &limit);
            if (error == NULL) {
                Flow *ranked = srch_leaderboard(engine->registry.items,
                                                reg_count(&engine->registry), limit, &kept);
                for (int index = 0; index < kept; index++) {
                    met_render_rank(index + 1, &ranked[index], ack, sizeof ack);
                    printf("%s\n", ack);
                }
                printf("TOTAL ranked=%d\n", kept);
                free(ranked);
            }
        }
    } else if (strcmp(name, "REPORT") == 0) {
        error = lex_require(&pairs, NULL, 0, NULL, 0);
        if (error == NULL) {
            Stats stats;
            met_stats(engine->registry.items, reg_count(&engine->registry), &stats);
            met_render_report(&stats, ack, sizeof ack);
            printf("%s\n", ack);
        }
    } else {
        error = "UNKNOWN_CMD";
    }
    if (error != NULL) {
        printf("ERR %s\n", error);
    }
}

int main(void) {
    OperationEngine engine;
    ops_init(&engine);
    char line[LINE_TEXT_MAX];
    while (fgets(line, sizeof line, stdin) != NULL) {
        size_t length = strlen(line);
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[--length] = '\0';
        }
        bool stop = false;
        main_dispatch(&engine, line, &stop);
        if (stop) {
            break;
        }
    }
    ops_free(&engine);
    return 0;
}
