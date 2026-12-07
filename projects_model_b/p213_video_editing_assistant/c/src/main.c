#include "common.h"

static void emit(StatusCode status) {
    printf("ERR %s\n", st_text(status));
}

static bool pair_present(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->npairs; ++i) {
        if (strcmp(line->pairs[i].key, key) == 0) return true;
    }
    return false;
}

static const char *const *lower_actions(void) {
    static const char *const actions[] = {"trim", "color_boost", "stabilize",
                                          "reframe", "keep", "balance"};
    return actions;
}

static bool dispatch(OpsContext *ctx, const ParsedLine *parsed) {
    const char *command = parsed->command;
    if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) return true;
    StatusCode status = ST_OK;
    char line[LINE_CAP];
    if (strcmp(command, "REGISTER") == 0) {
        static const char *const allowed[] = {"id", "dur", "quality", "motion", "tilt"};
        status = reject_keys(parsed, allowed, 5);
        char cid[ID_CAP];
        int64_t dur = 0, quality = 0, motion = 0, tilt = 0;
        if (status == ST_OK) status = lex_id(parsed, cid);
        if (status == ST_OK) status = lex_int(parsed, "dur", true, 0, &dur);
        if (status == ST_OK) status = require_range(dur, 1000, 600000, &dur);
        if (status == ST_OK) status = lex_int(parsed, "quality", true, 0, &quality);
        if (status == ST_OK) status = require_range(quality, 0, 100, &quality);
        if (status == ST_OK) status = lex_int(parsed, "motion", true, 0, &motion);
        if (status == ST_OK) status = require_range(motion, 0, 100, &motion);
        if (status == ST_OK) status = lex_int(parsed, "tilt", true, 0, &tilt);
        if (status == ST_OK) status = require_range(tilt, 0, 100, &tilt);
        if (status == ST_OK) status = ops_register(ctx, cid, dur, quality, motion, tilt, line, sizeof(line));
        if (status == ST_OK) printf("%s\n", line); else emit(status);
        return false;
    }
    if (strcmp(command, "UPDATE") == 0) {
        static const char *const allowed[] = {"id", "quality", "motion", "tilt"};
        status = reject_keys(parsed, allowed, 4);
        char cid[ID_CAP];
        if (status == ST_OK) status = lex_id(parsed, cid);
        bool hq = pair_present(parsed, "quality"), hm = pair_present(parsed, "motion");
        bool ht = pair_present(parsed, "tilt");
        int64_t quality = 0, motion = 0, tilt = 0;
        if (status == ST_OK && hq) status = lex_int(parsed, "quality", true, 0, &quality);
        if (status == ST_OK && hq) status = require_range(quality, 0, 100, &quality);
        if (status == ST_OK && hm) status = lex_int(parsed, "motion", true, 0, &motion);
        if (status == ST_OK && hm) status = require_range(motion, 0, 100, &motion);
        if (status == ST_OK && ht) status = lex_int(parsed, "tilt", true, 0, &tilt);
        if (status == ST_OK && ht) status = require_range(tilt, 0, 100, &tilt);
        if (status == ST_OK && !hq && !hm && !ht) status = ST_BAD_ARG;
        if (status == ST_OK) status = ops_update(ctx, cid, hq, quality, hm, motion, ht, tilt, line, sizeof(line));
        if (status == ST_OK) printf("%s\n", line); else emit(status);
        return false;
    }
    if (strcmp(command, "REMOVE") == 0) {
        static const char *const allowed[] = {"id"};
        status = reject_keys(parsed, allowed, 1);
        char cid[ID_CAP];
        if (status == ST_OK) status = lex_id(parsed, cid);
        if (status == ST_OK) status = ops_remove(ctx, cid, line, sizeof(line));
        if (status == ST_OK) printf("%s\n", line); else emit(status);
        return false;
    }
    if (strcmp(command, "ROLLBACK") == 0) {
        static const char *const allowed[] = {"n"};
        status = reject_keys(parsed, allowed, 1);
        int64_t steps = 0;
        if (status == ST_OK) status = lex_int(parsed, "n", true, 0, &steps);
        if (status == ST_OK) status = require_range(steps, 1, 64, &steps);
        if (status == ST_OK) status = ops_rollback(ctx, steps, line, sizeof(line));
        if (status == ST_OK) printf("%s\n", line); else emit(status);
        return false;
    }
    if (strcmp(command, "FILTER") == 0) {
        static const char *const allowed[] = {"qmin", "qmax", "dmax", "action", "sort", "order", "k"};
        status = reject_keys(parsed, allowed, 7);
        FilterOptions options = {0, 100, 600000, "", "score", true, 100};
        int64_t value = 0;
        if (status == ST_OK) status = lex_int(parsed, "qmin", false, 0, &value);
        if (status == ST_OK) status = require_range(value, 0, 100, &options.qmin);
        if (status == ST_OK) status = lex_int(parsed, "qmax", false, 100, &value);
        if (status == ST_OK) status = require_range(value, 0, 100, &options.qmax);
        if (status == ST_OK) status = lex_int(parsed, "dmax", false, 600000, &value);
        if (status == ST_OK) status = require_range(value, 1, 600000, &options.dmax);
        if (status == ST_OK) status = lex_enum(parsed, "action", lower_actions(), 6, false, "", options.action);
        if (status == ST_OK) {
            for (char *p = options.action; *p != '\0'; ++p) *p = (char)toupper((unsigned char)*p);
        }
        if (status == ST_OK) status = lex_enum(parsed, "sort", (const char *const[]){ "score", "id", "duration" }, 3, false, "score", options.sort_key);
        if (status == ST_OK) {
            char order[16];
            status = lex_enum(parsed, "order", (const char *const[]){ "asc", "desc" }, 2, false, "desc", order);
            options.descending = strcmp(order, "desc") == 0;
        }
        if (status == ST_OK) status = lex_int(parsed, "k", false, 100, &value);
        if (status == ST_OK) status = require_range(value, 0, 100, &options.limit);
        if (status == ST_OK) {
            char lines[MAX_LINES][LINE_CAP];
            int count = srch_filter(ctx->reg, &options, lines, MAX_LINES);
            for (int i = 0; i < count; ++i) printf("%s\n", lines[i]);
        } else emit(status);
        return false;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        static const char *const allowed[] = {"k", "metric", "order"};
        status = reject_keys(parsed, allowed, 3);
        int64_t limit = 0;
        if (status == ST_OK) status = lex_int(parsed, "k", true, 0, &limit);
        if (status == ST_OK) status = require_range(limit, 1, 50, &limit);
        char metric[16], order[16];
        if (status == ST_OK) status = lex_enum(parsed, "metric", (const char *const[]){ "score", "quality", "duration" }, 3, false, "score", metric);
        if (status == ST_OK) status = lex_enum(parsed, "order", (const char *const[]){ "asc", "desc" }, 2, false, "desc", order);
        if (status == ST_OK) {
            char lines[64][LINE_CAP];
            int count = srch_leaderboard(ctx->reg, limit, metric, strcmp(order, "desc") == 0, lines, 64);
            printf("COUNT %d\n", count);
            for (int i = 0; i < count; ++i) printf("%s\n", lines[i]);
        } else emit(status);
        return false;
    }
    if (strcmp(command, "REPORT") == 0) {
        if (parsed->npairs != 0) { emit(ST_BAD_ARG); return false; }
        char lines[4][LINE_CAP];
        int count = met_report(ctx->reg, lines, 4);
        for (int i = 0; i < count; ++i) printf("%s\n", lines[i]);
        return false;
    }
    printf("ERR CMD\n");
    return false;
}

int cli_run(FILE *input) {
    static Registry registry;
    static OpsContext context;
    reg_init(&registry);
    ops_init(&context, &registry);
    char line[512];
    while (fgets(line, sizeof(line), input) != NULL) {
        ParsedLine parsed;
        StatusCode status = lex_line(line, &parsed);
        if (status == ST_EMPTY) continue;
        if (status != ST_OK) { emit(status); continue; }
        if (dispatch(&context, &parsed)) break;
    }
    return 0;
}

int main(void) {
    return cli_run(stdin);
}
