#include "common.h"

static const char *DEFINE_REQUIRED[] = {"id", "instrument", "tempo", "steps"};
static const char *PLACE_REQUIRED[] = {"id", "step", "note", "vel"};
static const char *CLEAR_REQUIRED[] = {"id", "step"};
static const char *UPDATE_REQUIRED[] = {"id"};
static const char *UPDATE_OPTIONAL[] = {"tempo", "steps"};
static const char *FILTER_OPTIONAL[] = {"instrument", "tempo_min", "tempo_max",
                                        "sort", "top"};
static const char *REPORT_OPTIONAL[] = {"id"};
static const char *ROLLBACK_REQUIRED[] = {"n"};

static bool blank_line(const char *line)
{
    for (const char *p = line; *p != '\0'; ++p) {
        if (!isspace((unsigned char)*p)) {
            return false;
        }
    }
    return true;
}

static StatusCode dispatch(const Parsed *parsed, Context *context, bool *mutated)
{
    *mutated = false;
    if (strcmp(parsed->command, "DEFINE") == 0) {
        if (lex_check(parsed, DEFINE_REQUIRED, 4, NULL, 0) != ST_OK) {
            return ST_BAD_ARG;
        }
        int64_t tempo = 0;
        int64_t steps = 0;
        StatusCode status = lex_int(lex_get(parsed, "tempo"), 40, 240, &tempo);
        if (status == ST_OK) {
            status = lex_int(lex_get(parsed, "steps"), 4, 64, &steps);
        }
        if (status != ST_OK) {
            return status;
        }
        status = ops_define(context, lex_get(parsed, "id"),
                            lex_get(parsed, "instrument"), tempo, steps);
        *mutated = status == ST_OK;
        return status;
    }
    if (strcmp(parsed->command, "PLACE") == 0) {
        if (lex_check(parsed, PLACE_REQUIRED, 4, NULL, 0) != ST_OK) {
            return ST_BAD_ARG;
        }
        int64_t step = 0;
        int64_t note = 0;
        int64_t vel = 0;
        StatusCode status = lex_int(lex_get(parsed, "step"), 0, 63, &step);
        if (status == ST_OK) {
            status = lex_int(lex_get(parsed, "note"), 0, 127, &note);
        }
        if (status == ST_OK) {
            status = lex_int(lex_get(parsed, "vel"), 1, 127, &vel);
        }
        if (status != ST_OK) {
            return status;
        }
        status = ops_place(context, lex_get(parsed, "id"), step, note, vel);
        *mutated = status == ST_OK;
        return status;
    }
    if (strcmp(parsed->command, "CLEAR") == 0) {
        if (lex_check(parsed, CLEAR_REQUIRED, 2, NULL, 0) != ST_OK) {
            return ST_BAD_ARG;
        }
        int64_t step = 0;
        StatusCode status = lex_int(lex_get(parsed, "step"), 0, 63, &step);
        if (status != ST_OK) {
            return status;
        }
        status = ops_clear(context, lex_get(parsed, "id"), step);
        *mutated = status == ST_OK;
        return status;
    }
    if (strcmp(parsed->command, "UPDATE") == 0) {
        if (lex_check(parsed, UPDATE_REQUIRED, 1, UPDATE_OPTIONAL, 2) != ST_OK) {
            return ST_BAD_ARG;
        }
        const char *tempo_raw = lex_get(parsed, "tempo");
        const char *steps_raw = lex_get(parsed, "steps");
        if (tempo_raw == NULL && steps_raw == NULL) {
            return ST_BAD_ARG;
        }
        int64_t tempo = 0;
        int64_t steps = 0;
        StatusCode status = ST_OK;
        if (tempo_raw != NULL) {
            status = lex_int(tempo_raw, 40, 240, &tempo);
        }
        if (status == ST_OK && steps_raw != NULL) {
            status = lex_int(steps_raw, 4, 64, &steps);
        }
        if (status != ST_OK) {
            return status;
        }
        status = ops_update(context, lex_get(parsed, "id"), tempo_raw != NULL,
                            tempo, steps_raw != NULL, steps);
        *mutated = status == ST_OK;
        return status;
    }
    if (strcmp(parsed->command, "FILTER") == 0) {
        if (lex_check(parsed, NULL, 0, FILTER_OPTIONAL, 5) != ST_OK) {
            return ST_BAD_ARG;
        }
        const char *instrument = lex_get(parsed, "instrument");
        if (instrument == NULL) {
            instrument = "all";
        }
        int ignored = 0;
        if (strcmp(instrument, "all") != 0 &&
            dom_instrument(instrument, &ignored) != ST_OK) {
            return ST_BAD_ARG;
        }
        int64_t tempo_min = 40;
        int64_t tempo_max = 240;
        const char *minimum_raw = lex_get(parsed, "tempo_min");
        const char *maximum_raw = lex_get(parsed, "tempo_max");
        StatusCode status = ST_OK;
        if (minimum_raw != NULL) {
            status = lex_int(minimum_raw, 0, 1000, &tempo_min);
        }
        if (status == ST_OK && maximum_raw != NULL) {
            status = lex_int(maximum_raw, 0, 1000, &tempo_max);
        }
        if (status != ST_OK) {
            return status;
        }
        if (tempo_min > tempo_max) {
            return ST_BAD_ARG;
        }
        const char *mode = lex_get(parsed, "sort");
        if (mode == NULL) {
            mode = "id";
        }
        if (strcmp(mode, "id") != 0 && strcmp(mode, "tempo") != 0 &&
            strcmp(mode, "density") != 0 && strcmp(mode, "energy") != 0 &&
            strcmp(mode, "hits") != 0) {
            return ST_BAD_ARG;
        }
        int64_t top = 100;
        const char *top_raw = lex_get(parsed, "top");
        if (top_raw != NULL) {
            status = lex_int(top_raw, 0, 100, &top);
            if (status != ST_OK) {
                return status;
            }
        }
        return srch_filter(context, instrument, tempo_min, tempo_max, mode, top);
    }
    if (strcmp(parsed->command, "REPORT") == 0) {
        if (lex_check(parsed, NULL, 0, REPORT_OPTIONAL, 1) != ST_OK) {
            return ST_BAD_ARG;
        }
        const char *id = lex_get(parsed, "id");
        if (id != NULL) {
            Loop *loop = reg_find(context, id);
            if (loop == NULL) {
                return ST_NOT_FOUND;
            }
            met_detail(loop);
        } else {
            met_aggregate(context);
        }
        return ST_OK;
    }
    if (strcmp(parsed->command, "ROLLBACK") == 0) {
        if (lex_check(parsed, ROLLBACK_REQUIRED, 1, NULL, 0) != ST_OK) {
            return ST_BAD_ARG;
        }
        int64_t count = 0;
        StatusCode status = lex_int(lex_get(parsed, "n"), 1, 10000, &count);
        if (status != ST_OK) {
            return status;
        }
        return jrn_rollback(context, count);
    }
    return ST_UNKNOWN;
}

int main(void)
{
    Context *context = (Context *)calloc(1, sizeof(Context));
    if (context == NULL) {
        printf("ERR INTERNAL\n");
        return 1;
    }
    char line[4096];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (blank_line(line)) {
            continue;
        }
        Parsed parsed;
        StatusCode status = lex_parse(line, &parsed);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (strcmp(parsed.command, "EXIT") == 0 ||
            strcmp(parsed.command, "QUIT") == 0) {
            if (parsed.count != 0) {
                printf("ERR SYNTAX\n");
                continue;
            }
            break;
        }
        bool mutated = false;
        status = dispatch(&parsed, context, &mutated);
        if (status != ST_OK) {
            printf("ERR %s\n", status_name(status));
            continue;
        }
        if (mutated) {
            jrn_record(context);
        }
    }
    free(context);
    return 0;
}
