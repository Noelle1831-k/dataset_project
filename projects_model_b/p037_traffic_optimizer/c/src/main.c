#include "common.h"

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[8192];
    char out[8192];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenList tokens;
        lex_split(line, &tokens);
        if (tokens.count == 0) continue;
        lex_upper(tokens.items[0]);
        if (strcmp(tokens.items[0], "EXIT") == 0 || strcmp(tokens.items[0], "QUIT") == 0) break;
        TokenList args;
        args.count = tokens.count - 1;
        for (int index = 1; index < tokens.count; ++index) {
            snprintf(args.items[index - 1], LEX_MAX_TOKEN, "%s", tokens.items[index]);
        }
        StatusCode status = ST_OK;
        int mutation = 0;
        if (strcmp(tokens.items[0], "REGISTER") == 0) {
            mutation = 1;
            if ((status = jrn_remember(&journal, &registry)) == ST_OK)
                status = ops_register(&registry, &args, out, sizeof(out));
        } else if (strcmp(tokens.items[0], "UPDATE") == 0) {
            mutation = 1;
            if ((status = jrn_remember(&journal, &registry)) == ST_OK)
                status = ops_update(&registry, &args, out, sizeof(out));
        } else if (strcmp(tokens.items[0], "REMOVE") == 0) {
            mutation = 1;
            if ((status = jrn_remember(&journal, &registry)) == ST_OK)
                status = ops_remove(&registry, &args, out, sizeof(out));
        } else if (strcmp(tokens.items[0], "ROUTE") == 0) {
            status = ops_route(&registry, &args, out, sizeof(out));
        } else if (strcmp(tokens.items[0], "FILTER") == 0) {
            status = srch_filter(&registry, &args, out, sizeof(out));
        } else if (strcmp(tokens.items[0], "REPORT") == 0) {
            status = args.count == 0 ? met_report(&registry, out, sizeof(out)) : ST_SYNTAX;
        } else if (strcmp(tokens.items[0], "ROLLBACK") == 0) {
            KeyValues kv;
            const char *allowed[] = {"steps"};
            int64_t steps = 0, roads = 0;
            status = lex_parse_kv(&args, allowed, 1, &kv);
            if (status == ST_OK) status = lex_decode_int(lex_kv_get(&kv, "steps"), 1, 1000000LL, &steps);
            if (status == ST_OK) status = jrn_rollback(&journal, &registry, steps, &roads);
            if (status == ST_OK) snprintf(out, sizeof(out), "OK ROLLBACK steps=%" PRId64 " roads=%" PRId64, steps, roads);
        } else {
            status = ST_SYNTAX;
        }
        if (mutation && status != ST_OK) jrn_discard(&journal);
        if (status == ST_OK) printf("%s\n", out);
        else printf("ERR %s\n", status_name(status));
    }
    reg_free(&registry);
    jrn_free(&journal);
    return 0;
}
