#include "common.h"

static void response_add(Response *response, const char *line) {
    if (response->line_count >= MAX_RESPONSE_LINES) {
        return;
    }
    snprintf(response->lines[response->line_count], RESPONSE_LINE_MAX, "%s", line);
    response->line_count++;
}

static void response_error(Response *response, StatusCode status) {
    response_add(response, lex_status_text(status));
}

static void dispatch(Registry *reg, Journal *journal, int argc, char *argv[],
                     Response *response) {
    response->line_count = 0;
    response->stop = false;
    if (!lex_command_shape(argc, argv)) {
        response_error(response, ST_SYNTAX);
        return;
    }
    const char *name = argv[0];
    char output[RESPONSE_LINE_MAX];
    if (strcmp(name, "EXIT") == 0 || strcmp(name, "QUIT") == 0) {
        response->stop = true;
        return;
    }
    if (strcmp(name, "REGISTER") == 0) {
        if (!lex_identifier(argv[1]) || !lex_game_code(argv[2])) {
            response_error(response, ST_BAD_ARG);
            return;
        }
        int64_t skill = 0;
        StatusCode status = lex_checked(argv[3], 0, 10000, &skill);
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        Strategy strategy;
        if (!dom_parse_strategy(argv[4], &strategy)) {
            response_error(response, ST_BAD_ARG);
            return;
        }
        status = ops_register(reg, journal, argv[1], argv[2], skill,
                              strategy, output, sizeof(output));
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        response_add(response, output);
        return;
    }
    if (strcmp(name, "RECORD") == 0) {
        if (!lex_identifier(argv[1])) {
            response_error(response, ST_BAD_ARG);
            return;
        }
        int64_t score = 0;
        StatusCode status = lex_checked(argv[2], 0, 1000, &score);
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        int64_t table = 0;
        status = lex_checked(argv[3], 2, 8, &table);
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        status = ops_record(reg, journal, argv[1], score, table,
                            output, sizeof(output));
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        response_add(response, output);
        return;
    }
    if (strcmp(name, "PREDICT") == 0) {
        if (!lex_identifier(argv[1])) {
            response_error(response, ST_BAD_ARG);
            return;
        }
        int64_t table = 0;
        StatusCode status = lex_checked(argv[2], 2, 8, &table);
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        status = ops_predict(reg, argv[1], table, output, sizeof(output));
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        response_add(response, output);
        return;
    }
    if (strcmp(name, "LEADERBOARD") == 0) {
        if (!lex_game_code(argv[1])) {
            response_error(response, ST_BAD_ARG);
            return;
        }
        int64_t limit = 5;
        if (argc == 3) {
            StatusCode status = lex_checked(argv[2], 1, 10, &limit);
            if (status != ST_OK) {
                response_error(response, status);
                return;
            }
        }
        RankedPlayer ranking[MAX_PLAYERS];
        int count = srch_rank_players(reg, argv[1], ranking, MAX_PLAYERS);
        count = srch_top_k(ranking, count, limit);
        snprintf(output, sizeof(output), "LEADERBOARD %s %d", argv[1], count);
        response_add(response, output);
        for (int index = 0; index < count; index++) {
            snprintf(output, sizeof(output), "RANK %d %s %" PRId64,
                     index + 1, ranking[index].player_id,
                     ranking[index].score);
            response_add(response, output);
        }
        return;
    }
    if (strcmp(name, "INSPECT") == 0) {
        if (!lex_identifier(argv[1])) {
            response_error(response, ST_NOT_FOUND);
            return;
        }
        Player *player = reg_find(reg, argv[1]);
        if (player == NULL) {
            response_error(response, ST_NOT_FOUND);
            return;
        }
        met_format_inspect(player, output, sizeof(output));
        response_add(response, output);
        return;
    }
    if (strcmp(name, "ROLLBACK") == 0) {
        int64_t steps = 0;
        StatusCode status = lex_checked(argv[1], 1, 1000, &steps);
        if (status != ST_OK) {
            response_error(response, status);
            return;
        }
        if (!jrn_replay_depth(journal, steps)) {
            response_error(response, ST_EMPTY);
            return;
        }
        int remaining = jrn_rollback(reg, journal, steps);
        if (remaining < 0) {
            response_error(response, ST_EMPTY);
            return;
        }
        met_format_rollback(steps, remaining, output, sizeof(output));
        response_add(response, output);
        return;
    }
    if (strcmp(name, "STATS") == 0) {
        if (!lex_game_code(argv[1])) {
            response_error(response, ST_BAD_ARG);
            return;
        }
        Player *players[MAX_PLAYERS];
        int player_count = reg_players_for_game(reg, argv[1], players,
                                                MAX_PLAYERS);
        int64_t values[MAX_SCORES];
        int value_count = srch_range_scores(reg, argv[1], 0, 1000,
                                            values, MAX_SCORES);
        ScoreStats stats;
        met_score_stats(values, value_count, &stats);
        met_format_stats(argv[1], player_count, &stats, output, sizeof(output));
        response_add(response, output);
        return;
    }
    response_error(response, ST_SYNTAX);
}

int main(void) {
    Registry registry;
    Journal journal;
    reg_init(&registry);
    jrn_init(&journal);
    char line[1024];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *tokens[MAX_TOKENS];
        int argc = lex_split(line, tokens, MAX_TOKENS);
        if (argc < 0) {
            puts("ERR SYNTAX");
            continue;
        }
        if (argc == 0) {
            continue;
        }
        Response response;
        dispatch(&registry, &journal, argc, tokens, &response);
        for (int index = 0; index < response.line_count; index++) {
            puts(response.lines[index]);
        }
        if (response.stop) {
            break;
        }
    }
    return 0;
}
