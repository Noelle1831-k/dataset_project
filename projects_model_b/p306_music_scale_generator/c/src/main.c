#include "common.h"

static const char *const INSPECT_ALLOWED[] = {"id"};
static const char *const INSPECT_REQUIRED[] = {"id"};

static StatusCode inspect_command(OperationEngine *engine, const ParsedLine *line) {
    StatusCode status = lex_require_keys(line, INSPECT_ALLOWED, 1, INSPECT_REQUIRED, 1);
    if (status != ST_OK) {
        return status;
    }
    char id[MAX_ID + 1];
    status = lex_id_arg(line, "id", id, sizeof(id));
    if (status != ST_OK) {
        return status;
    }
    ScaleEntity entity;
    status = reg_require(engine->registry, id, &entity);
    if (status == ST_OK) {
        met_print_inspect(&entity);
    }
    return status;
}

static StatusCode dispatch(OperationEngine *engine, const ParsedLine *line) {
    const char *verb = line->command;
    OpsResult result;
    StatusCode status = ST_SYNTAX;
    if (strcmp(verb, "CREATE") == 0) {
        status = ops_create(engine, line, &result);
        if (status == ST_OK) {
            met_print_operation(&result);
        }
        return status;
    }
    if (strcmp(verb, "TRANSPOSE") == 0) {
        status = ops_transpose(engine, line, &result);
        if (status == ST_OK) {
            met_print_operation(&result);
        }
        return status;
    }
    if (strcmp(verb, "REMOVE") == 0) {
        status = ops_remove(engine, line, &result);
        if (status == ST_OK) {
            met_print_operation(&result);
        }
        return status;
    }
    if (strcmp(verb, "ROLLBACK") == 0) {
        status = ops_rollback(engine, line, &result);
        if (status == ST_OK) {
            met_print_operation(&result);
        }
        return status;
    }
    if (strcmp(verb, "FILTER") == 0) {
        ScaleEntity matches[MAX_ENTITIES];
        int match_count = 0;
        status = srch_filter(engine->registry, line, matches, &match_count);
        if (status == ST_OK) {
            met_print_filter(matches, match_count);
        }
        return status;
    }
    if (strcmp(verb, "LEADERBOARD") == 0) {
        RankResult ranked;
        status = srch_rank(engine->registry, line, &ranked);
        if (status == ST_OK) {
            met_print_leaderboard(&ranked);
        }
        return status;
    }
    if (strcmp(verb, "INSPECT") == 0) {
        return inspect_command(engine, line);
    }
    return ST_SYNTAX;
}

int main(void) {
    Registry registry;
    JournalLog journal;
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (lex_blank(line)) {
            continue;
        }
        ParsedLine parsed;
        StatusCode status = lex_parse(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", err_name(status));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 || strcmp(parsed.command, "QUIT") == 0) {
            break;
        }
        status = dispatch(&engine, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", err_name(status));
        }
    }
    jrn_free(&journal);
    return 0;
}
