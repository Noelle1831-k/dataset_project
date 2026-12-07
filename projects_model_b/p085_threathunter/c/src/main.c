#include "common.h"

static const char *const MAIN_ID_KEYS[] = {"id", NULL};

static const char *main_error_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUP_ID";
        case ST_EMPTY: return "EMPTY";
        default: return "SYNTAX";
    }
}

static StatusCode main_route(const TokenList *tokens, int start,
                             Registry *registry, Journal *journal) {
    const char *command = tokens->items[0];
    char output[256];
    StatusCode status = ST_OK;
    if (strcmp(command, "REGISTER") == 0) {
        status = ops_register(registry, journal, tokens, start, output, sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        return status;
    }
    if (strcmp(command, "UPDATE") == 0) {
        status = ops_update(registry, journal, tokens, start, output, sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        return status;
    }
    if (strcmp(command, "REMOVE") == 0) {
        status = ops_remove(registry, journal, tokens, start, output, sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        return status;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        status = ops_rollback(registry, journal, tokens, start, output, sizeof(output));
        if (status == ST_OK) printf("%s\n", output);
        return status;
    }
    if (strcmp(command, "FILTER") == 0) {
        FilterSpec spec;
        status = srch_parse_filter(tokens, start, &spec);
        if (status != ST_OK) return status;
        RecordList chosen;
        status = srch_filter(registry, &spec, &chosen);
        if (status != ST_OK) return status;
        printf("FILTER count=%d\n", chosen.count);
        for (int index = 0; index < chosen.count; ++index) {
            met_render_threat(&chosen.items[index], output, sizeof(output));
            printf("%s\n", output);
        }
        return ST_OK;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        int top = 0;
        status = srch_parse_leaderboard(tokens, start, &top);
        if (status != ST_OK) return status;
        RecordList chosen;
        status = srch_rank(registry, top, &chosen);
        if (status != ST_OK) return status;
        printf("LEADERBOARD count=%d\n", chosen.count);
        for (int index = 0; index < chosen.count; ++index) {
            const Threat *record = &chosen.items[index];
            printf("RANK %d id=%s risk=%lld severity=%d confidence=%d\n",
                   index + 1, record->id, (long long)dom_risk(record),
                   record->severity, record->confidence);
        }
        return ST_OK;
    }
    if (strcmp(command, "REPORT") == 0) {
        Args args;
        status = lex_parse_args(tokens, start, &args);
        if (status != ST_OK) return status;
        status = arg_ensure_known(&args, MAIN_ID_KEYS);
        if (status != ST_OK) return status;
        if (args.count == 0) {
            Metrics metrics;
            met_compute(registry, &metrics);
            met_render_summary(&metrics, output, sizeof(output));
            printf("%s\n", output);
            return ST_OK;
        }
        if (args.count != 1 || arg_get(&args, "id") == NULL) {
            return ST_BAD_ARG;
        }
        char id[25];
        status = lex_store_id(arg_get(&args, "id"), id);
        if (status != ST_OK) return status;
        Threat *record = reg_get(registry, id);
        if (record == NULL) return ST_NOT_FOUND;
        met_render_threat(record, output, sizeof(output));
        printf("%s\n", output);
        return ST_OK;
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[2048];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        lex_trim(line);
        if (line[0] == '\0') {
            continue;
        }
        TokenList tokens;
        StatusCode status = lex_tokenize(line, &tokens);
        if (status != ST_OK || tokens.count == 0) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (strcmp(tokens.items[0], "EXIT") == 0 ||
            strcmp(tokens.items[0], "QUIT") == 0) {
            break;
        }
        status = main_route(&tokens, 1, &registry, &journal);
        if (status != ST_OK) {
            printf("ERR %s\n", main_error_text(status));
        }
    }
    return 0;
}
