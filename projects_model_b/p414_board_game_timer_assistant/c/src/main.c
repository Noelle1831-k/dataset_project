#include "common.h"

#define OUTPUT_CAP (1u << 20)

static Engine g_engine;
static char g_output[OUTPUT_CAP];

static void upper_copy(char *dest, size_t cap, const char *src)
{
    size_t index;
    for (index = 0; index + 1 < cap && src[index] != '\0'; index += 1) {
        dest[index] = (char)toupper((unsigned char)src[index]);
    }
    dest[index] = '\0';
}

static void lower_copy(char *dest, size_t cap, const char *src)
{
    size_t index;
    for (index = 0; index + 1 < cap && src[index] != '\0'; index += 1) {
        dest[index] = (char)tolower((unsigned char)src[index]);
    }
    dest[index] = '\0';
}

static void render_error(const CliError *err, OutBuf *out)
{
    if (err->detail[0] != '\0') {
        out_line(out, "ERR %s %s", st_name(err->code), err->detail);
    } else {
        out_line(out, "ERR %s", st_name(err->code));
    }
}

static StatusCode dispatch(Engine *engine, const ParsedLine *line,
                           OutBuf *out, CliError *err, bool *stop)
{
    const char *cmd = line->cmd;
    static const char *const order[] = {"id", "phase", "turns", "budget",
                                        "alert"};
    static const char *const id_only[] = {"id"};
    static const char *const n_only[] = {"n"};
    char ident[17];
    char phase[13];
    int64_t turns;
    int64_t budget;
    int64_t alert;
    StatusCode status;

    if (strcmp(cmd, "EXIT") == 0 || strcmp(cmd, "QUIT") == 0) {
        status = lex_check(line, NULL, 0, NULL, 0, err);
        if (status != ST_OK) {
            return status;
        }
        out_line(out, "BYE timers=%d", reg_size(&engine->registry));
        *stop = true;
        return ST_OK;
    }
    if (strcmp(cmd, "REGISTER") == 0) {
        status = lex_check(line, order, 5, order, 5, err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_name(line, "id", 16, ident, sizeof(ident), err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_name(line, "phase", 12, phase, sizeof(phase), err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(line, "turns", 1, 99, &turns, err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(line, "budget", 1, 86400, &budget, err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(line, "alert", 1, budget, &alert, err);
        if (status != ST_OK) {
            return status;
        }
        return ops_register(engine, ident, phase, turns, budget, alert, out,
                            err);
    }
    if (strcmp(cmd, "TICK") == 0) {
        static const char *const tick_keys[] = {"id", "sec"};
        int64_t seconds;
        status = lex_check(line, tick_keys, 2, tick_keys, 2, err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_name(line, "id", 16, ident, sizeof(ident), err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(line, "sec", 1, 86400, &seconds, err);
        if (status != ST_OK) {
            return status;
        }
        return ops_tick(engine, ident, seconds, out, err);
    }
    if (strcmp(cmd, "HOLD") == 0 || strcmp(cmd, "RESUME") == 0 ||
        strcmp(cmd, "NEXT") == 0) {
        status = lex_check(line, id_only, 1, id_only, 1, err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_name(line, "id", 16, ident, sizeof(ident), err);
        if (status != ST_OK) {
            return status;
        }
        if (strcmp(cmd, "HOLD") == 0) {
            return ops_hold(engine, ident, out, err);
        }
        if (strcmp(cmd, "RESUME") == 0) {
            return ops_resume(engine, ident, out, err);
        }
        return ops_next(engine, ident, out, err);
    }
    if (strcmp(cmd, "ROLLBACK") == 0) {
        int64_t count;
        status = lex_check(line, n_only, 1, n_only, 1, err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_int(line, "n", 1, 10000, &count, err);
        if (status != ST_OK) {
            return status;
        }
        return ops_rollback(engine, count, out, err);
    }
    if (strcmp(cmd, "FILTER") == 0) {
        static const char *const filter_keys[] = {"phase", "state", "alert"};
        const char *raw;
        char state[12];
        char band_text[8];
        int band = -1;
        status = lex_check(line, filter_keys, 3, NULL, 0, err);
        if (status != ST_OK) {
            return status;
        }
        phase[0] = '\0';
        if (lex_get(line, "phase") != NULL) {
            status = lex_name(line, "phase", 12, phase, sizeof(phase), err);
            if (status != ST_OK) {
                return status;
            }
        }
        state[0] = '\0';
        raw = lex_get(line, "state");
        if (raw != NULL) {
            upper_copy(state, sizeof(state), raw);
            if (strcmp(state, "ACTIVE") != 0 &&
                strcmp(state, "PAUSED") != 0 &&
                strcmp(state, "FINISHED") != 0) {
                err_set(err, ST_BAD_ARG, "state=%s", raw);
                return ST_BAD_ARG;
            }
        }
        raw = lex_get(line, "alert");
        if (raw != NULL) {
            lower_copy(band_text, sizeof(band_text), raw);
            if (strcmp(band_text, "yes") == 0) {
                band = 1;
            } else if (strcmp(band_text, "no") == 0) {
                band = 0;
            } else {
                err_set(err, ST_BAD_ARG, "alert=%s", raw);
                return ST_BAD_ARG;
            }
        }
        return ops_filter(engine, phase, state, band, out);
    }
    if (strcmp(cmd, "RANK") == 0) {
        static const char *const rank_keys[] = {"k", "phase"};
        int64_t limit = 10;
        status = lex_check(line, rank_keys, 2, NULL, 0, err);
        if (status != ST_OK) {
            return status;
        }
        if (lex_get(line, "k") != NULL) {
            status = lex_int(line, "k", 1, 50, &limit, err);
            if (status != ST_OK) {
                return status;
            }
        }
        phase[0] = '\0';
        if (lex_get(line, "phase") != NULL) {
            status = lex_name(line, "phase", 12, phase, sizeof(phase), err);
            if (status != ST_OK) {
                return status;
            }
        }
        return ops_rank(engine, limit, phase, out);
    }
    if (strcmp(cmd, "REPORT") == 0) {
        status = lex_check(line, id_only, 1, id_only, 1, err);
        if (status != ST_OK) {
            return status;
        }
        status = lex_name(line, "id", 16, ident, sizeof(ident), err);
        if (status != ST_OK) {
            return status;
        }
        return ops_report(engine, ident, out, err);
    }
    if (strcmp(cmd, "STATS") == 0) {
        status = lex_check(line, NULL, 0, NULL, 0, err);
        if (status != ST_OK) {
            return status;
        }
        return ops_stats(engine, out);
    }
    err_set(err, ST_SYNTAX, "cmd=%s", cmd);
    return ST_SYNTAX;
}

int main(void)
{
    char raw[MAX_LINE];
    OutBuf out;
    reg_init(&g_engine.registry);
    jrn_init(&g_engine.journal);
    g_engine.commands = 0;
    g_engine.ticks = 0;
    g_engine.rollbacks = 0;
    out_init(&out, g_output, OUTPUT_CAP);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *line = lex_trim(raw);
        ParsedLine parsed;
        CliError err;
        bool stop = false;
        StatusCode status;
        err.code = ST_OK;
        err.detail[0] = '\0';
        if (line[0] == '\0' || line[0] == '#') {
            continue;
        }
        status = lex_parse(line, &parsed, &err);
        if (status != ST_OK) {
            render_error(&err, &out);
            continue;
        }
        status = dispatch(&g_engine, &parsed, &out, &err, &stop);
        if (status != ST_OK) {
            render_error(&err, &out);
        }
        if (stop) {
            break;
        }
    }
    fwrite(out.data, 1, out.len, stdout);
    return 0;
}
