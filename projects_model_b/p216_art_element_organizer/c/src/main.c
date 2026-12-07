#include "common.h"

static void uppercase(char *text) {
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

int main(void) {
    static char line[LINE_CAP];
    static char tokens[TOKEN_MAX][TOKEN_LEN];
    static Element selected[MAX_ELEMENTS];
    static const char *const leader_fields[] = {"k"};
    Engine *engine = ops_create();
    if (engine == NULL) return 1;

    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntok = lex_tokenize(line, tokens, TOKEN_MAX);
        if (ntok == 0) continue;
        char command[TOKEN_LEN];
        snprintf(command, sizeof(command), "%s", tokens[0]);
        uppercase(command);
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) break;
        if (strcmp(command, "REGISTER") == 0) {
            char out[128];
            ops_register(engine, tokens, ntok, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "UPDATE") == 0) {
            char out[128];
            ops_update(engine, tokens, ntok, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "REMOVE") == 0) {
            char out[128];
            ops_remove(engine, tokens, ntok, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            char out[128];
            ops_rollback(engine, tokens, ntok, out, sizeof(out));
            printf("%s\n", out);
        } else if (strcmp(command, "FILTER") == 0) {
            Filter filter;
            memset(&filter, 0, sizeof(filter));
            const char *error = NULL;
            if (srch_parse_filter(tokens, ntok, &filter, &error) != ST_OK) {
                printf("%s\n", error);
                continue;
            }
            size_t count = srch_filter(engine->registry.items,
                                       engine->registry.count,
                                       &filter, selected, MAX_ELEMENTS);
            met_render_elements(selected, count);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            Fields fields;
            const char *error = NULL;
            if (lex_parse_fields(tokens, ntok, 1, leader_fields, 1,
                                 &fields, &error) != ST_OK
                || !lex_field_has(&fields, "k")) {
                printf("ERR ARG\n");
                continue;
            }
            const char *text = NULL;
            lex_field_get(&fields, "k", &text);
            int64_t limit = 0;
            if (lex_parse_int(text, 1, 1000000, &limit, &error) != ST_OK) {
                printf("%s\n", error);
                continue;
            }
            size_t count = srch_ranked(engine->registry.items,
                                       engine->registry.count, limit,
                                       selected, MAX_ELEMENTS);
            met_render_ranked(selected, count);
        } else if (strcmp(command, "STATS") == 0) {
            if (ntok != 1) {
                printf("ERR ARG\n");
                continue;
            }
            Stats stats;
            met_compute(engine->registry.items, engine->registry.count, &stats);
            met_render_stats(&stats);
        } else {
            printf("ERR ARG\n");
        }
    }
    ops_destroy(engine);
    return 0;
}
