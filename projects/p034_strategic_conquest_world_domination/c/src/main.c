#include "app.h"

static int emit_mutation(Game *game, History *history, const char *command, int argc, char **argv,
                         char lines[][LINE_LEN]) {
    history_push(history, game);
    if (strcmp(command, "MARCH") == 0) {
        int source_id = 0;
        int target_id = 0;
        int sent = 0;
        if (!arg_count(argc, 4)) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!parse_int(argv[1], &source_id) || !parse_int(argv[2], &target_id) || !parse_int(argv[3], &sent)) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "ERR ARG_TYPE");
            return 1;
        }
        MarchResult payload;
        const char *error = do_march(game, source_id, target_id, sent, &payload);
        if (error != NULL) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "%s", error);
            return 1;
        }
        march_text(lines[0], LINE_LEN, "OK MARCH", &payload);
        return 1;
    }
    if (strcmp(command, "RECRUIT") == 0) {
        int territory_id = 0;
        int amount = 0;
        int new_troops = 0;
        int gold = 0;
        if (!arg_count(argc, 3)) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!parse_int(argv[1], &territory_id) || !parse_int(argv[2], &amount)) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "ERR ARG_TYPE");
            return 1;
        }
        const char *error = do_recruit(game, territory_id, amount, &new_troops, &gold);
        if (error != NULL) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "%s", error);
            return 1;
        }
        snprintf(lines[0], LINE_LEN, "OK RECRUIT territory=%d troops=%d gold=%d", territory_id, new_troops, gold);
        return 1;
    }
    if (strcmp(command, "FORTIFY") == 0) {
        int territory_id = 0;
        int points = 0;
        int new_defense = 0;
        int gold = 0;
        if (!arg_count(argc, 3)) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!parse_int(argv[1], &territory_id) || !parse_int(argv[2], &points)) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "ERR ARG_TYPE");
            return 1;
        }
        const char *error = do_fortify(game, territory_id, points, &new_defense, &gold);
        if (error != NULL) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "%s", error);
            return 1;
        }
        snprintf(lines[0], LINE_LEN, "OK FORTIFY territory=%d defense=%d gold=%d", territory_id, new_defense, gold);
        return 1;
    }
    history_discard(history);
    snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_COMMAND");
    return 1;
}

static int report_command(Game *game, int argc, char **argv, char lines[][LINE_LEN], int max_lines) {
    if (argc < 2) {
        snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
        return 1;
    }
    const char *kind = argv[1];
    if (strcmp(kind, "STATE") == 0) {
        if (argc > 3) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        const char *owner = argc == 3 ? argv[2] : "";
        if (owner[0] != '\0' && !owner_exists(owner)) {
            snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_OWNER");
            return 1;
        }
        return report_state(game, owner, lines, max_lines);
    }
    if (strcmp(kind, "EVAL") == 0) {
        if (argc > 3) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        const char *owner = argc == 3 ? argv[2] : "P1";
        if (!owner_exists(owner)) {
            snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_OWNER");
            return 1;
        }
        evaluation_line(lines[0], LINE_LEN, game, owner);
        return 1;
    }
    if (strcmp(kind, "STATS") == 0) {
        if (!arg_count(argc, 2)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        global_stats(lines[0], LINE_LEN, game);
        return 1;
    }
    if (strcmp(kind, "TERRITORY") == 0 || strcmp(kind, "ADJACENT") == 0) {
        int region_id = 0;
        if (!arg_count(argc, 3)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!parse_int(argv[2], &region_id)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_TYPE");
            return 1;
        }
        int count = strcmp(kind, "TERRITORY") == 0
            ? report_territory(game, region_id, lines, max_lines)
            : report_adjacent(game, region_id, lines, max_lines);
        if (count == 0) {
            snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_TERRITORY");
            return 1;
        }
        return count;
    }
    if (strcmp(kind, "OWNER") == 0) {
        if (!arg_count(argc, 3)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!owner_exists(argv[2])) {
            snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_OWNER");
            return 1;
        }
        int count = report_owner(game, argv[2], lines, max_lines);
        if (count == 0) {
            snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_OWNER");
            return 1;
        }
        return count;
    }
    if (strcmp(kind, "PATH") == 0) {
        int start_id = 0;
        int end_id = 0;
        if (!arg_count(argc, 4)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!parse_int(argv[2], &start_id) || !parse_int(argv[3], &end_id)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_TYPE");
            return 1;
        }
        if (!report_path(lines[0], LINE_LEN, game, start_id, end_id)) {
            snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_TERRITORY");
        }
        return 1;
    }
    if (strcmp(kind, "RANK") == 0) {
        int limit = 3;
        if (argc > 3) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (argc == 3 && !valid_limit(argv[2], 1, 3, &limit)) {
            snprintf(lines[0], LINE_LEN, "ERR RANGE");
            return 1;
        }
        return ranking_lines(game, limit, lines, max_lines);
    }
    snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_REPORT");
    return 1;
}

int dispatch(int argc, char **argv, Game *game, int *initialized, History *history,
             char lines[][LINE_LEN], int max_lines, int *done) {
    *done = 0;
    if (argc == 0) {
        return 0;
    }
    if (strcmp(argv[0], "QUIT") == 0) {
        if (!arg_count(argc, 1)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
        } else {
            snprintf(lines[0], LINE_LEN, "OK QUIT");
            *done = 1;
        }
        return 1;
    }
    if (strcmp(argv[0], "INIT") == 0) {
        int scenario = 0;
        if (!arg_count(argc, 2)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!parse_int(argv[1], &scenario)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_TYPE");
            return 1;
        }
        if (scenario < 1 || scenario > 3) {
            snprintf(lines[0], LINE_LEN, "ERR RANGE");
            return 1;
        }
        init_game(game, scenario);
        *initialized = 1;
        history_clear(history);
        snprintf(lines[0], LINE_LEN, "OK INIT scenario=%d turn=1 max_turns=20 territories=7", scenario);
        return 1;
    }
    if (!*initialized) {
        snprintf(lines[0], LINE_LEN, "ERR NO_INIT");
        return 1;
    }
    if (strcmp(argv[0], "MARCH") == 0 || strcmp(argv[0], "RECRUIT") == 0 ||
        strcmp(argv[0], "FORTIFY") == 0) {
        return emit_mutation(game, history, argv[0], argc, argv, lines);
    }
    if (strcmp(argv[0], "STEP") == 0) {
        int gained = 0;
        int actions = 0;
        char ai_lines[4][LINE_LEN];
        if (!arg_count(argc, 1)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        history_push(history, game);
        const char *error = do_step(game, &gained, ai_lines, 4, &actions);
        if (error != NULL) {
            history_discard(history);
            snprintf(lines[0], LINE_LEN, "%s", error);
            return 1;
        }
        snprintf(lines[0], LINE_LEN, "OK STEP turn=%d income=%d ai_actions=%d", game->turn, gained, actions);
        int count = 1;
        for (int index = 0; index < actions && count < max_lines; index++) {
            snprintf(lines[count], LINE_LEN, "%s", ai_lines[index]);
            count++;
        }
        return count;
    }
    if (strcmp(argv[0], "UNDO") == 0) {
        Game restored;
        if (!arg_count(argc, 1)) {
            snprintf(lines[0], LINE_LEN, "ERR ARG_COUNT");
            return 1;
        }
        if (!history_undo(history, &restored)) {
            snprintf(lines[0], LINE_LEN, "ERR HISTORY_EMPTY");
            return 1;
        }
        *game = restored;
        snprintf(lines[0], LINE_LEN, "OK UNDO turn=%d gold=%d", game->turn, get_faction(game, "P1")->gold);
        return 1;
    }
    if (strcmp(argv[0], "REPORT") == 0) {
        return report_command(game, argc, argv, lines, max_lines);
    }
    snprintf(lines[0], LINE_LEN, "ERR UNKNOWN_COMMAND");
    return 1;
}

int main(void) {
    Game game;
    History history;
    char raw[512];
    int initialized = 0;
    memset(&game, 0, sizeof(game));
    history_init(&history);
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        char *tokens[TOKEN_LIMIT];
        int argc = split_tokens(raw, tokens, TOKEN_LIMIT);
        if (argc == 0) {
            continue;
        }
        char lines[16][LINE_LEN];
        int done = 0;
        int count = dispatch(argc, tokens, &game, &initialized, &history, lines, 16, &done);
        for (int index = 0; index < count; index++) {
            printf("%s\n", lines[index]);
        }
        if (done) {
            break;
        }
    }
    return 0;
}
