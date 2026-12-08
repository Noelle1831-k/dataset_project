#include "common.h"

static void print_error(StatusCode status) {
    printf("ERR %s\n", status_text(status));
}

static int handle_line(const char *text, Registry *reg, Journal *journal) {
    Lexed line;
    StatusCode status;
    int parsed = lex_tokenize(text, &line, &status);
    if (parsed <= 0) {
        if (parsed < 0) print_error(status);
        return 0;
    }
    if (strcmp(line.command, "EXIT") == 0 || strcmp(line.command, "QUIT") == 0) return 1;
    if (strcmp(line.command, "REGISTER") == 0) {
        RegisterResult result;
        status = ops_register(reg, journal, &line, &result);
        if (status == ST_OK) printf("OK REGISTER car=%s\n", result.car);
        else print_error(status);
        return 0;
    }
    if (strcmp(line.command, "TUNE") == 0) {
        TuneResult result;
        status = ops_tune(reg, journal, &line, &result);
        if (status == ST_OK) {
            printf("OK TUNE car=%s power=%" PRId64 " grip=%" PRId64 "\n",
                   result.car, result.power, result.grip);
        } else print_error(status);
        return 0;
    }
    if (strcmp(line.command, "RUN") == 0) {
        RunResult result;
        status = ops_run(reg, journal, &line, &result);
        if (status == ST_OK) {
            printf("OK RUN car=%s score=%" PRId64 " best=%" PRId64 " runs=%" PRId64 "\n",
                   result.car, result.score, result.best, result.runs);
        } else print_error(status);
        return 0;
    }
    if (strcmp(line.command, "ROLLBACK") == 0) {
        const char *const required[] = {"steps"};
        status = lex_require(&line, required, 1, NULL, 0);
        if (status != ST_OK) { print_error(status); return 0; }
        int64_t steps = lex_decode_int(lex_get(&line, "steps"), &status);
        if (status != ST_OK || steps < 1 || steps > 1000) { print_error(ST_BAD_ARG); return 0; }
        int64_t restored = jrn_rollback(journal, reg, steps, &status);
        if (status != ST_OK) print_error(status);
        else printf("OK ROLLBACK restored=%" PRId64 "\n", restored);
        return 0;
    }
    if (strcmp(line.command, "LEADERBOARD") == 0) {
        const char *const required[] = {"limit"};
        const char *const optional[] = {"min_score", "car"};
        status = lex_require(&line, required, 1, optional, 2);
        if (status != ST_OK) { print_error(status); return 0; }
        int64_t limit = lex_decode_int(lex_get(&line, "limit"), &status);
        const char *min_text = lex_get(&line, "min_score");
        int64_t min_score = min_text == NULL ? 0 : lex_decode_int(min_text, &status);
        if (status != ST_OK || limit < 1 || limit > 256 || min_score < 0 || min_score > 1000000) {
            print_error(ST_BAD_ARG); return 0;
        }
        if (reg_count(reg) == 0) { print_error(ST_EMPTY); return 0; }
        RankRow rows[TD_MAX_CARS];
        int count = srch_leaderboard(reg, limit, min_score, lex_get(&line, "car"), rows);
        printf("LEADERBOARD count=%d\n", count);
        for (int i = 0; i < count; ++i) {
            char buffer[160];
            met_render_rank(&rows[i], buffer, sizeof(buffer));
            printf("%s\n", buffer);
        }
        return 0;
    }
    if (strcmp(line.command, "REPORT") == 0) {
        status = lex_require(&line, NULL, 0, NULL, 0);
        if (status != ST_OK) { print_error(status); return 0; }
        if (reg_count(reg) == 0) { print_error(ST_EMPTY); return 0; }
        Metrics metrics;
        char buffer[256];
        met_evaluate(reg, &metrics);
        met_render_report(&metrics, buffer, sizeof(buffer));
        printf("%s\n", buffer);
        return 0;
    }
    print_error(ST_UNKNOWN_COMMAND);
    return 0;
}

int main(void) {
    Registry reg;
    Journal journal;
    char line[4096];
    reg_init(&reg);
    jrn_init(&journal);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        if (handle_line(line, &reg, &journal)) break;
    }
    jrn_destroy(&journal);
    return 0;
}
