#include "common.h"

static StatusCode route(const TokenVec *tokens, OperationEngine *engine,
                        Registry *registry, Journal *journal, OutBuf *out,
                        bool *stop)
{
    char command[32];
    snprintf(command, sizeof(command), "%s", tokens->items[0]);
    for (size_t index = 0; command[index] != '\0'; ++index) {
        command[index] = (char)toupper((unsigned char)command[index]);
    }
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (tokens->count != 1) {
            return ST_BAD_SYNTAX;
        }
        *stop = true;
        return ST_OK;
    }
    if (strcmp(command, "DEFINE") == 0) {
        return ops_define(engine, tokens, out);
    }
    if (strcmp(command, "UPDATE") == 0) {
        return ops_update(engine, tokens, out);
    }
    if (strcmp(command, "REMOVE") == 0) {
        return ops_remove(engine, tokens, out);
    }
    if (strcmp(command, "CONVERT") == 0) {
        return ops_convert(engine, tokens, out);
    }
    if (strcmp(command, "FILTER") == 0) {
        static const char *allowed[] = {"category", "from"};
        static const char *required[] = {"category"};
        static const char *optional[] = {"from"};
        PairSet pairs;
        StatusCode status = lex_pairs(tokens, 1, allowed, 2, &pairs);
        if (status != ST_OK) {
            return status;
        }
        status = lex_required(&pairs, required, 1, optional, 1);
        if (status != ST_OK) {
            return status;
        }
        char category[MAX_NAME], source[MAX_NAME];
        if (lex_name(kv_get(&pairs, "category"), category) != ST_OK) {
            return ST_BAD_NAME;
        }
        bool has_source = kv_has(&pairs, "from");
        if (has_source && lex_name(kv_get(&pairs, "from"), source) != ST_OK) {
            return ST_BAD_NAME;
        }
        Record records[MAX_RECORDS];
        size_t count = srch_filter(registry, category,
                                   has_source ? source : NULL,
                                   records, MAX_RECORDS);
        char line[MAX_OUT_LEN];
        met_stats(records, count, line, sizeof(line));
        out_push(out, line);
        for (size_t index = 0; index < count; ++index) {
            met_record(&records[index], line, sizeof(line));
            out_push(out, line);
        }
        return ST_OK;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        static const char *allowed[] = {"category", "k"};
        static const char *required[] = {"category"};
        static const char *optional[] = {"k"};
        PairSet pairs;
        StatusCode status = lex_pairs(tokens, 1, allowed, 2, &pairs);
        if (status != ST_OK) {
            return status;
        }
        status = lex_required(&pairs, required, 1, optional, 1);
        if (status != ST_OK) {
            return status;
        }
        char category[MAX_NAME];
        if (lex_name(kv_get(&pairs, "category"), category) != ST_OK) {
            return ST_BAD_NAME;
        }
        int64_t k = DEFAULT_K;
        if (kv_has(&pairs, "k") &&
            lex_int(kv_get(&pairs, "k"), 1, 100, &k) != ST_OK) {
            return ST_BAD_INT;
        }
        Record records[MAX_RECORDS];
        size_t count = srch_leaderboard(registry, category, k,
                                        records, MAX_RECORDS);
        met_ranks(records, count, out);
        return ST_OK;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        static const char *allowed[] = {"steps"};
        PairSet pairs;
        StatusCode status = lex_pairs(tokens, 1, allowed, 1, &pairs);
        if (status != ST_OK) {
            return status;
        }
        status = lex_required(&pairs, allowed, 1, NULL, 0);
        if (status != ST_OK) {
            return status;
        }
        int64_t steps = 0;
        if (lex_int(kv_get(&pairs, "steps"), -MAX_INT, MAX_INT, &steps) != ST_OK) {
            return ST_BAD_INT;
        }
        if (steps < 1) {
            return ST_NO_HISTORY;
        }
        int64_t restored = 0, sequence = 0, count = 0;
        status = jrn_rollback(journal, registry, steps, &restored, &sequence,
                              &count);
        if (status != ST_OK) {
            return status;
        }
        char line[MAX_OUT_LEN];
        snprintf(line, sizeof(line),
                 "OK ROLLBACK steps=%" PRId64 " records=%" PRId64
                 " seq=%" PRId64,
                 restored, count, sequence);
        out_push(out, line);
        return ST_OK;
    }
    return ST_UNKNOWN;
}

int main(void)
{
    static Registry registry;
    static Journal journal;
    OperationEngine engine;
    char buffer[8192];
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        TokenVec tokens;
        OutBuf out;
        bool stop = false;
        lex_tokenize(buffer, &tokens);
        if (tokens.count == 0) {
            continue;
        }
        out_reset(&out);
        StatusCode status = route(&tokens, &engine, &registry, &journal,
                                  &out, &stop);
        if (status != ST_OK) {
            printf("ERR %s\n", status_text(status));
        } else {
            for (size_t index = 0; index < out.count; ++index) {
                printf("%s\n", out.items[index]);
            }
        }
        if (stop) {
            break;
        }
    }
    return 0;
}
