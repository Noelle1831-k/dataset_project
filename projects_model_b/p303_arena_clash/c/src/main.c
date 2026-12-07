#include "common.h"

static const char *INIT_MODES[] = {"duel", "team"};
static const char *HEROES[] = {"blade", "guard", "scout"};
static const char *TEAMS[] = {"red", "blue"};
static const char *TEAM_FILTERS[] = {"all", "red", "blue"};
static const char *STATUS_FILTERS[] = {"all", "active", "down"};
static const char *SORTS[] = {"score", "wins", "damage", "id"};

static void main_error(const char *code)
{
    printf("ERR %s\n", code);
}

static void main_result(const OperationResult *result)
{
    printf("%s\n", result->message);
}

static bool main_handle(Engine *engine, const TokenizedLine *line)
{
    const char *error;

    if (strcmp(line->command, "EXIT") == 0 ||
        strcmp(line->command, "QUIT") == 0) {
        if (line->arg_count > 0) {
            main_error("ARGS");
            return false;
        }
        return true;
    }
    if (strcmp(line->command, "INIT") == 0) {
        static const char *const optional[] = {"mode", "limit"};
        char mode[8];
        int limit;
        const char *raw_limit;

        error = lex_check_keys(line, NULL, 0, optional, 2);
        if (error != NULL) {
            main_error(error);
            return false;
        }
        error = lex_parse_choice(lex_arg_or(line, "mode", "team"),
                                 INIT_MODES, 2, mode, sizeof(mode));
        if (error != NULL) {
            main_error(error);
            return false;
        }
        raw_limit = lex_arg_or(line, "limit",
                               strcmp(mode, "duel") == 0 ? "2" : "8");
        error = lex_parse_int(raw_limit, 1, 64, &limit);
        if (error != NULL) {
            main_error(error);
            return false;
        }
        if (strcmp(mode, "duel") == 0 && limit != 2) {
            main_error("RANGE");
            return false;
        }
        {
            OperationResult result = ops_init(engine, mode, limit);
            main_result(&result);
        }
        return false;
    }
    if (strcmp(line->command, "REGISTER") == 0) {
        static const char *const required[] = {"id", "hero", "team",
                                               "atk", "def"};
        const char *pid = lex_arg_get(line, "id");
        char hero[8];
        char team[8];
        int attack;
        int defense;

        error = lex_check_keys(line, required, 5, NULL, 0);
        if (error == NULL && !lex_valid_slug(pid)) {
            error = "BAD_ID";
        }
        if (error == NULL) {
            error = lex_parse_choice(lex_arg_get(line, "hero"), HEROES, 3,
                                     hero, sizeof(hero));
        }
        if (error == NULL) {
            error = lex_parse_choice(lex_arg_get(line, "team"), TEAMS, 2,
                                     team, sizeof(team));
        }
        if (error == NULL) {
            error = lex_parse_int(lex_arg_get(line, "atk"), 1, 20, &attack);
        }
        if (error == NULL) {
            error = lex_parse_int(lex_arg_get(line, "def"), 0, 20, &defense);
        }
        if (error != NULL) {
            main_error(error);
            return false;
        }
        {
            OperationResult result =
                ops_register(engine, pid, hero, team, attack, defense);
            main_result(&result);
        }
        return false;
    }
    if (strcmp(line->command, "STRIKE") == 0) {
        static const char *const required[] = {"attacker", "target", "power"};
        int power;

        error = lex_check_keys(line, required, 3, NULL, 0);
        if (error == NULL) {
            error = lex_parse_int(lex_arg_get(line, "power"), 0, 20, &power);
        }
        if (error != NULL) {
            main_error(error);
            return false;
        }
        {
            OperationResult result =
                ops_strike(engine, lex_arg_get(line, "attacker"),
                           lex_arg_get(line, "target"), power);
            main_result(&result);
        }
        return false;
    }
    if (strcmp(line->command, "REMOVE") == 0) {
        static const char *const required[] = {"id"};
        const char *pid = lex_arg_get(line, "id");

        error = lex_check_keys(line, required, 1, NULL, 0);
        if (error == NULL && !lex_valid_slug(pid)) {
            error = "BAD_ID";
        }
        if (error != NULL) {
            main_error(error);
            return false;
        }
        {
            OperationResult result = ops_remove(engine, pid);
            main_result(&result);
        }
        return false;
    }
    if (strcmp(line->command, "ROLLBACK") == 0) {
        static const char *const required[] = {"steps"};
        int steps;

        error = lex_check_keys(line, required, 1, NULL, 0);
        if (error == NULL) {
            error = lex_parse_int(lex_arg_get(line, "steps"), 1, 20, &steps);
        }
        if (error != NULL) {
            main_error(error);
            return false;
        }
        {
            OperationResult result = ops_rollback(engine, steps);
            main_result(&result);
        }
        return false;
    }
    if (strcmp(line->command, "LEADERBOARD") == 0) {
        static const char *const optional[] = {"team", "status", "sort",
                                               "limit"};
        char team[8];
        char status[8];
        char sort[8];
        int limit;
        DomPlayer rows[20];
        size_t count;

        error = lex_check_keys(line, NULL, 0, optional, 4);
        if (error == NULL) {
            error = lex_parse_choice(lex_arg_or(line, "team", "all"),
                                     TEAM_FILTERS, 3, team, sizeof(team));
        }
        if (error == NULL) {
            error = lex_parse_choice(lex_arg_or(line, "status", "all"),
                                     STATUS_FILTERS, 3, status,
                                     sizeof(status));
        }
        if (error == NULL) {
            error = lex_parse_choice(lex_arg_or(line, "sort", "score"), SORTS,
                                     4, sort, sizeof(sort));
        }
        if (error == NULL) {
            error = lex_parse_int(lex_arg_or(line, "limit", "5"), 1, 20,
                                  &limit);
        }
        if (error != NULL) {
            main_error(error);
            return false;
        }
        count = srch_rank(&engine->registry, team, status, sort, limit,
                          rows, 20);
        met_render_rank(rows, count, sort, stdout);
        return false;
    }
    if (strcmp(line->command, "STATS") == 0) {
        if (line->arg_count > 0) {
            main_error("ARGS");
            return false;
        }
        met_render_stats(engine, stdout);
        return false;
    }
    main_error("UNKNOWN_CMD");
    return false;
}

int main(void)
{
    Engine *engine = calloc(1, sizeof(Engine));
    char line[AD_LINE_MAX];

    if (engine == NULL) {
        return 0;
    }
    ops_default(engine);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        TokenizedLine token;
        const char *error = lex_tokenize(line, &token);
        if (error != NULL) {
            main_error(error);
            continue;
        }
        if (token.command[0] == '\0') {
            continue;
        }
        if (main_handle(engine, &token)) {
            break;
        }
    }
    free(engine);
    return 0;
}
