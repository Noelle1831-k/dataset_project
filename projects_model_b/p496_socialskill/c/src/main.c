#include "common.h"

static int dispatch(char **tokens, int ntokens, OperationEngine *engine, Lines *lines) {
    const char *command = tokens[0];
    Args args;
    StatusCode status = ST_OK;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
        if (ntokens != 1) {
            out_addf(lines, "ERR ARGS");
            return 0;
        }
        return 1;
    }
    if (strcmp(command, "REGISTER") == 0) {
        const char *const required[] = {"id", "name", "focus"};
        if (!lex_parse_pairs(tokens + 1, ntokens - 1, required, 3, NULL, 0, &args, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        status = ops_register(engine, &args, lines);
    } else if (strcmp(command, "PRACTICE") == 0) {
        const char *const required[] = {"id", "skill", "points"};
        if (!lex_parse_pairs(tokens + 1, ntokens - 1, required, 3, NULL, 0, &args, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        status = ops_practice(engine, &args, lines);
    } else if (strcmp(command, "GOAL") == 0) {
        const char *const required[] = {"id", "skill", "target"};
        if (!lex_parse_pairs(tokens + 1, ntokens - 1, required, 3, NULL, 0, &args, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        status = ops_goal(engine, &args, lines);
    } else if (strcmp(command, "ROLLBACK") == 0) {
        const char *const optional[] = {"steps"};
        if (!lex_parse_pairs(tokens + 1, ntokens - 1, NULL, 0, optional, 1, &args, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        status = ops_rollback(engine, &args, lines);
    } else if (strcmp(command, "REPORT") == 0) {
        const char *const required[] = {"id"};
        char *raw_id;
        if (!lex_parse_pairs(tokens + 1, ntokens - 1, required, 1, NULL, 0, &args, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        raw_id = args_get(&args, "id");
        if (raw_id == NULL || !lex_id(raw_id)) {
            out_addf(lines, "ERR VALUE");
            return 0;
        }
        status = met_report(engine->registry, raw_id, lines);
    } else if (strcmp(command, "LEADERBOARD") == 0) {
        const char *const required[] = {"skill"};
        const char *const optional[] = {"limit"};
        char *raw_skill;
        char *raw_limit;
        i64 limit;
        int skill;
        if (!lex_parse_pairs(tokens + 1, ntokens - 1, required, 1, optional, 1, &args, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        raw_skill = args_get(&args, "skill");
        raw_limit = args_get(&args, "limit");
        skill = raw_skill == NULL ? -1 : dom_skill_index(raw_skill);
        if (skill < 0) {
            out_addf(lines, "ERR VALUE");
            return 0;
        }
        if (raw_limit == NULL) raw_limit = "5";
        if (!lex_int(raw_limit, &limit, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        if (limit < 1 || limit > 50) {
            out_addf(lines, "ERR RANGE");
            return 0;
        }
        status = srch_leaderboard(engine->registry, skill, (int)limit, lines);
    } else if (strcmp(command, "MATCH") == 0) {
        const char *const required[] = {"id"};
        char *raw_id;
        if (!lex_parse_pairs(tokens + 1, ntokens - 1, required, 1, NULL, 0, &args, &status)) {
            out_addf(lines, "ERR %s", st_code(status));
            return 0;
        }
        raw_id = args_get(&args, "id");
        if (raw_id == NULL || !lex_id(raw_id)) {
            out_addf(lines, "ERR VALUE");
            return 0;
        }
        status = srch_match(engine->registry, raw_id, lines);
    } else {
        out_addf(lines, "ERR CMD");
        return 0;
    }
    if (status != ST_OK) out_addf(lines, "ERR %s", st_code(status));
    return 0;
}

int main(void) {
    static Registry registry;
    static Journal journal;
    char line[1024];
    char *tokens[MAX_TOKENS];
    OperationEngine engine;
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        int ntokens = lex_tokenize(line, tokens, MAX_TOKENS);
        int i;
        int stop;
        Lines lines;
        if (ntokens == 0) continue;
        lines.count = 0;
        stop = dispatch(tokens, ntokens, &engine, &lines);
        for (i = 0; i < lines.count; ++i) puts(lines.text[i]);
        if (stop) break;
    }
    return 0;
}
