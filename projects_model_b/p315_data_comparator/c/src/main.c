#include "common.h"

static void report_command(OpEngine *engine, char **tokens, int ntok) {
    if (ntok != 2) {
        printf("ERR ARGS\n");
        return;
    }
    if (!lex_is_id(tokens[1])) {
        printf("ERR ID\n");
        return;
    }
    DomDataset *dataset = reg_find(&engine->registry, tokens[1]);
    if (dataset == NULL) {
        printf("ERR NO_DATASET\n");
        return;
    }
    met_report(dataset);
}

static void engine_dispose(OpEngine *engine) {
    for (int index = 0; index < engine->registry.count; index += 1) {
        free(engine->registry.items[index].rows);
    }
    free(engine->registry.items);
    for (int index = 0; index < engine->journal.count; index += 1) {
        free(engine->journal.stacks[index].items);
    }
    free(engine->journal.stacks);
}

int main(void) {
    OpEngine engine;
    memset(&engine, 0, sizeof(engine));
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[12];
        const int ntok = lex_tokenize(line, tokens, 12);
        if (ntok == 0) {
            continue;
        }
        lex_upper(tokens[0]);
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        if (strcmp(tokens[0], "REGISTER") == 0) {
            ops_register(&engine, tokens, ntok);
        } else if (strcmp(tokens[0], "UPSERT") == 0) {
            ops_upsert(&engine, tokens, ntok);
        } else if (strcmp(tokens[0], "REMOVE") == 0) {
            ops_remove(&engine, tokens, ntok);
        } else if (strcmp(tokens[0], "ROLLBACK") == 0) {
            ops_rollback(&engine, tokens, ntok);
        } else if (strcmp(tokens[0], "COMPARE") == 0) {
            srch_compare(&engine, tokens, ntok);
        } else if (strcmp(tokens[0], "FILTER") == 0) {
            srch_filter(&engine, tokens, ntok);
        } else if (strcmp(tokens[0], "REPORT") == 0) {
            report_command(&engine, tokens, ntok);
        } else {
            printf("ERR CMD\n");
        }
    }
    engine_dispose(&engine);
    return 0;
}
