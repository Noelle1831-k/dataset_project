#include "common.h"

static StatusCode inspect_layer(Registry *registry, char **tokens, int ntok) {
    char key[ID_MAX + 1];
    if (ntok != 2) {
        return ST_BAD_ARG;
    }
    if (!lex_valid_id(tokens[1], key)) {
        return ST_ID;
    }
    Layer *layer = reg_find(registry, key);
    if (layer == NULL) {
        return ST_NOT_FOUND;
    }
    met_print_layer(layer);
    return ST_OK;
}

static StatusCode rank_layers(Registry *registry, char **tokens, int ntok) {
    int64_t limit = 0;
    if (ntok != 2) {
        return ST_BAD_ARG;
    }
    if (!lex_parse_i64(tokens[1], 1, 50, &limit)) {
        return ST_RANGE;
    }
    srch_rank(registry, limit);
    return ST_OK;
}

static StatusCode dispatch(Registry *registry, Journal *journal, char **tokens, int ntok) {
    const char *name = tokens[0];
    if (strcmp(name, "CREATE") == 0) {
        return ops_create(registry, journal, tokens, ntok);
    }
    if (strcmp(name, "STROKE") == 0) {
        return ops_stroke(registry, journal, tokens, ntok);
    }
    if (strcmp(name, "FILTER") == 0) {
        return ops_filter(registry, journal, tokens, ntok);
    }
    if (strcmp(name, "REMOVE") == 0) {
        return ops_remove(registry, journal, tokens, ntok);
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        return ops_rollback(registry, journal, tokens, ntok);
    }
    if (strcmp(name, "INSPECT") == 0) {
        return inspect_layer(registry, tokens, ntok);
    }
    if (strcmp(name, "RANK") == 0) {
        return rank_layers(registry, tokens, ntok);
    }
    return ST_CMD;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, (int)sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int ntok = lex_split(line, tokens, MAX_TOKENS);
        if (ntok == 0) {
            continue;
        }
        lex_upper(tokens[0]);
        if (strcmp(tokens[0], "EXIT") == 0 || strcmp(tokens[0], "QUIT") == 0) {
            break;
        }
        StatusCode status = dispatch(&registry, &journal, tokens, ntok);
        if (status != ST_OK) {
            printf("ERR %s\n", dom_status_code(status));
        }
    }
    return 0;
}
