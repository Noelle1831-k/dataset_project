#include "common.h"

static const char *KEY_ATHLETE[] = {"athlete"};
static const char *KEY_SPORT[] = {"sport"};
static const char *KEY_STEPS[] = {"steps"};
static const char *REGISTER_KEYS[] = {"athlete", "sport"};
static const char *LOG_KEYS[] = {"athlete", "game", "score", "minutes"};
static const char *REMOVE_KEYS[] = {"athlete", "game"};
static const char *RANK_OPTIONAL[] = {"limit"};

static bool read_id_value(const LexLine *line, const char *key, char *dest) {
    const char *text = lex_value(line, key);
    return text != NULL && lex_read_id(text, dest, ID_CAP) == ST_OK;
}

static bool read_number(const LexLine *line, const char *key,
                        int64_t low, int64_t high, int64_t *value) {
    const char *text = lex_value(line, key);
    return text != NULL && lex_read_bounded(text, low, high, value) == ST_OK;
}

static void route_command(const LexLine *line, OperationEngine *engine, Response *response) {
    char athlete_id[ID_CAP];
    char game[ID_CAP];
    int64_t score;
    int64_t minutes;
    int64_t steps;
    StatusCode status;

    if (strcmp(line->command, "EXIT") == 0 || strcmp(line->command, "QUIT") == 0) {
        if (!lex_require_exact(line, NULL, 0)) {
            resp_fail(response, ST_SYNTAX);
        } else {
            response->stop = true;
        }
        return;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        if (!lex_require_exact(line, REGISTER_KEYS, 2)) {
            resp_fail(response, ST_SYNTAX);
            return;
        }
        if (lex_value(line, "athlete") == NULL
            || lex_read_id(lex_value(line, "athlete"), athlete_id, ID_CAP) != ST_OK) {
            resp_fail(response, ST_BAD_ID);
            return;
        }
        if (!dom_valid_sport(lex_value(line, "sport"))) {
            resp_fail(response, ST_BAD_SPORT);
            return;
        }
        status = ops_register(engine, athlete_id, lex_value(line, "sport"), response);
        if (status != ST_OK) {
            resp_fail(response, status);
        }
        return;
    }
    if (strcmp(line->command, "LOG") == 0 || strcmp(line->command, "UPDATE") == 0) {
        bool logging = strcmp(line->command, "LOG") == 0;
        if (!lex_require_exact(line, LOG_KEYS, 4)) {
            resp_fail(response, ST_SYNTAX);
            return;
        }
        if (!read_id_value(line, "athlete", athlete_id)
            || !read_id_value(line, "game", game)) {
            resp_fail(response, ST_BAD_ID);
            return;
        }
        if (!read_number(line, "score", 0, 1000, &score)
            || !read_number(line, "minutes", 1, 600, &minutes)) {
            resp_fail(response, ST_BAD_ARG);
            return;
        }
        status = logging
            ? ops_log(engine, athlete_id, game, score, minutes, response)
            : ops_update(engine, athlete_id, game, score, minutes, response);
        if (status != ST_OK) {
            resp_fail(response, status);
        }
        return;
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        if (!lex_require_exact(line, REMOVE_KEYS, 2)) {
            resp_fail(response, ST_SYNTAX);
            return;
        }
        if (!read_id_value(line, "athlete", athlete_id)
            || !read_id_value(line, "game", game)) {
            resp_fail(response, ST_BAD_ID);
            return;
        }
        status = ops_remove(engine, athlete_id, game, response);
        if (status != ST_OK) {
            resp_fail(response, status);
        }
        return;
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        if (!lex_require_exact(line, KEY_STEPS, 1)) {
            resp_fail(response, ST_SYNTAX);
            return;
        }
        if (!read_number(line, "steps", 1, 100, &steps)) {
            resp_fail(response, ST_BAD_ARG);
            return;
        }
        status = ops_rollback(engine, steps, response);
        if (status != ST_OK) {
            resp_fail(response, status);
        }
        return;
    }
    if (strcmp(line->command, "REPORT") == 0) {
        Athlete *athlete;
        ReportStats stats;
        if (!lex_require_exact(line, KEY_ATHLETE, 1)) {
            resp_fail(response, ST_SYNTAX);
            return;
        }
        if (!read_id_value(line, "athlete", athlete_id)) {
            resp_fail(response, ST_BAD_ID);
            return;
        }
        athlete = reg_lookup(engine->registry, athlete_id, &status);
        if (athlete == NULL) {
            resp_fail(response, status);
            return;
        }
        status = met_calculate(athlete, &stats);
        if (status != ST_OK) {
            resp_fail(response, status);
            return;
        }
        met_format_report(athlete, &stats, response);
        return;
    }
    if (strcmp(line->command, "RANK") == 0) {
        Ranking ranking;
        const char *sport;
        int64_t limit = 3;
        if (!lex_require_optional(line, KEY_SPORT, 1, RANK_OPTIONAL, 1)) {
            resp_fail(response, ST_SYNTAX);
            return;
        }
        sport = lex_value(line, "sport");
        if (!dom_valid_sport(sport)) {
            resp_fail(response, ST_BAD_SPORT);
            return;
        }
        if (lex_value(line, "limit") != NULL
            && !read_number(line, "limit", 1, 20, &limit)) {
            resp_fail(response, ST_BAD_ARG);
            return;
        }
        status = srch_leaderboard(engine->registry, sport, limit, &ranking);
        if (status != ST_OK) {
            resp_fail(response, status);
            return;
        }
        met_format_rank(sport, &ranking, response);
        return;
    }
    resp_fail(response, ST_UNKNOWN);
}

int main(void) {
    Registry registry;
    Journal journal;
    OperationEngine engine;
    char input[2048];
    reg_init(&registry);
    jrn_init(&journal);
    engine.registry = &registry;
    engine.journal = &journal;
    while (fgets(input, sizeof(input), stdin) != NULL) {
        LexLine line;
        Response response;
        StatusCode status = lex_parse_line(input, &line);
        if (status != ST_OK) {
            printf("ERR %s\n", st_text(status));
            continue;
        }
        if (line.command[0] == '\0') {
            continue;
        }
        resp_init(&response);
        route_command(&line, &engine, &response);
        if (response.ok) {
            for (int index = 0; index < response.line_count; ++index) {
                printf("%s\n", response.lines[index]);
            }
        } else {
            printf("ERR %s\n", response.error);
        }
        if (response.stop) {
            break;
        }
    }
    return 0;
}
