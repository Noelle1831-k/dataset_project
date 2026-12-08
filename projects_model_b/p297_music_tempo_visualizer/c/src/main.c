#include "common.h"

static const char *status_name(StatusCode status) {
    if (status == ST_BAD_ARG) return "BAD_ARG";
    if (status == ST_NOT_FOUND) return "NOT_FOUND";
    if (status == ST_DUPLICATE) return "DUPLICATE";
    if (status == ST_EMPTY) return "EMPTY";
    return "SYNTAX";
}

static bool handle_report(Registry *reg, const Args *args, char *output, size_t cap,
                          StatusCode *status) {
    const char *id = lex_arg(args, "id");
    Track *track = NULL;
    Stats stats;
    if (!lex_is_track_id(id)) {
        *status = ST_BAD_ARG;
        return false;
    }
    track = reg_find(reg, id);
    if (track == NULL) {
        *status = ST_NOT_FOUND;
        return false;
    }
    met_compute(track, &stats);
    met_format_report(track, &stats, output, cap);
    *status = ST_OK;
    return true;
}

static bool handle_visual(Registry *reg, const Args *args, char *output, size_t cap,
                          StatusCode *status) {
    const char *id = lex_arg(args, "id");
    const char *mode = lex_arg(args, "mode");
    const char *width_text = lex_arg(args, "width");
    Track *track = NULL;
    Stats stats;
    int64_t width = 0;
    char spark[OUTPUT_CAP];
    if (!lex_is_track_id(id)) {
        *status = ST_BAD_ARG;
        return false;
    }
    track = reg_find(reg, id);
    if (track == NULL) {
        *status = ST_NOT_FOUND;
        return false;
    }
    if (!dom_valid_style(mode)) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (!lex_parse_int(width_text, 8, 64, &width, status)) {
        return false;
    }
    met_compute(track, &stats);
    met_render_spark(track, mode, (int)width, spark, sizeof(spark));
    snprintf(output, cap, "VISUAL id=%s mode=%s width=%" PRId64 " peak=%" PRId64
             "\nSPARK %s", track->id, mode, width, stats.peak, spark);
    *status = ST_OK;
    return true;
}

static bool handle_filter(Registry *reg, const Args *args, char *output, size_t cap,
                          StatusCode *status) {
    const char *min_text = lex_arg(args, "min_bpm");
    const char *max_text = lex_arg(args, "max_bpm");
    const char *style = lex_arg(args, "style");
    int64_t minimum = 0;
    int64_t maximum = 0;
    if (!lex_parse_int(min_text, 20, 300, &minimum, status) ||
        !lex_parse_int(max_text, 20, 300, &maximum, status)) {
        return false;
    }
    if (minimum > maximum) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (style != NULL && !dom_valid_style(style)) {
        *status = ST_BAD_ARG;
        return false;
    }
    srch_filter(reg, minimum, maximum, style, output, cap);
    *status = ST_OK;
    return true;
}

static bool handle_leaderboard(Registry *reg, const Args *args, char *output, size_t cap,
                               StatusCode *status) {
    const char *metric = lex_arg(args, "metric");
    const char *k_text = lex_arg(args, "k");
    int64_t limit = 0;
    if (strcmp(metric, "mean") != 0 && strcmp(metric, "peak") != 0 &&
        strcmp(metric, "variance") != 0) {
        *status = ST_BAD_ARG;
        return false;
    }
    if (!lex_parse_int(k_text, 1, 10, &limit, status)) {
        return false;
    }
    srch_leaderboard(reg, metric, limit, output, cap);
    *status = ST_OK;
    return true;
}

int main(void) {
    Registry reg;
    Journal jrn;
    OperationEngine engine;
    char line[1024];
    char output[OUTPUT_CAP];
    reg_init(&reg);
    jrn_init(&jrn);
    engine.reg = &reg;
    engine.jrn = &jrn;
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int token_count = lex_split(line, tokens, MAX_TOKENS);
        Args args;
        StatusCode status = ST_OK;
        bool ok = true;
        bool stop = false;
        const char *command = NULL;
        if (token_count == 0) {
            continue;
        }
        command = tokens[0];
        output[0] = '\0';
        if (strcmp(command, "EXIT") == 0 || strcmp(command, "QUIT") == 0) {
            if (token_count != 1) {
                printf("ERR SYNTAX\n");
                continue;
            }
            stop = true;
        } else if (strcmp(command, "LOAD") == 0) {
            const char *const allowed[] = {"id", "bpm", "bars", "style"};
            const char *const required[] = {"id", "bpm", "bars", "style"};
            ok = lex_decode(tokens + 1, token_count - 1, allowed, 4, required, 4,
                            &args, &status) &&
                 ops_load(&engine, &args, output, sizeof(output), &status);
        } else if (strcmp(command, "SET") == 0) {
            const char *const allowed[] = {"id", "bar", "bpm"};
            const char *const required[] = {"id", "bar", "bpm"};
            ok = lex_decode(tokens + 1, token_count - 1, allowed, 3, required, 3,
                            &args, &status) &&
                 ops_set(&engine, &args, output, sizeof(output), &status);
        } else if (strcmp(command, "ROLLBACK") == 0) {
            const char *const allowed[] = {"id"};
            const char *const required[] = {"id"};
            ok = lex_decode(tokens + 1, token_count - 1, allowed, 1, required, 1,
                            &args, &status) &&
                 ops_rollback(&engine, &args, output, sizeof(output), &status);
        } else if (strcmp(command, "REPORT") == 0) {
            const char *const allowed[] = {"id"};
            const char *const required[] = {"id"};
            ok = lex_decode(tokens + 1, token_count - 1, allowed, 1, required, 1,
                            &args, &status) &&
                 handle_report(&reg, &args, output, sizeof(output), &status);
        } else if (strcmp(command, "VISUALIZE") == 0) {
            const char *const allowed[] = {"id", "mode", "width"};
            const char *const required[] = {"id", "mode", "width"};
            ok = lex_decode(tokens + 1, token_count - 1, allowed, 3, required, 3,
                            &args, &status) &&
                 handle_visual(&reg, &args, output, sizeof(output), &status);
        } else if (strcmp(command, "FILTER") == 0) {
            const char *const allowed[] = {"min_bpm", "max_bpm", "style"};
            const char *const required[] = {"min_bpm", "max_bpm"};
            ok = lex_decode(tokens + 1, token_count - 1, allowed, 3, required, 2,
                            &args, &status) &&
                 handle_filter(&reg, &args, output, sizeof(output), &status);
        } else if (strcmp(command, "LEADERBOARD") == 0) {
            const char *const allowed[] = {"metric", "k"};
            const char *const required[] = {"metric", "k"};
            ok = lex_decode(tokens + 1, token_count - 1, allowed, 2, required, 2,
                            &args, &status) &&
                 handle_leaderboard(&reg, &args, output, sizeof(output), &status);
        } else {
            status = ST_SYNTAX;
            ok = false;
        }
        if (!ok) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (stop) {
            break;
        }
        if (output[0] != '\0') {
            printf("%s\n", output);
        }
    }
    jrn_free(&jrn);
    reg_free(&reg);
    return 0;
}
