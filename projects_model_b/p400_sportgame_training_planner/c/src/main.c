#include "common.h"

static const char *status_text(StatusCode status)
{
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUP: return "DUP";
        case ST_STATE: return "STATE";
        case ST_CAP: return "CAP";
        default: return "OK";
    }
}

static int handle_report(const LexCommand *cmd, Registry *registry)
{
    static const char *const required[] = {"athlete"};
    if (!lex_require(cmd, required, 1, NULL, 0)) {
        printf("ERR ARG\n");
        return 1;
    }
    Athlete *athlete = reg_find_athlete(registry, lex_get(cmd, "athlete"));
    if (athlete == NULL) {
        printf("ERR NOT_FOUND\n");
        return 1;
    }
    Plan plans[MAX_PLANS];
    int count = reg_completed_plans(registry, athlete->id, plans, MAX_PLANS);
    char out[320];
    met_report(athlete, plans, count, out, sizeof(out));
    printf("%s\n", out);
    return 1;
}

static int handle_leaderboard(const LexCommand *cmd, Registry *registry)
{
    static const char *const optional[] = {"sport", "top"};
    if (!lex_require(cmd, NULL, 0, optional, 2)) {
        printf("ERR ARG\n");
        return 1;
    }
    const char *sport = lex_get(cmd, "sport");
    if (sport != NULL && !dom_is_sport(sport)) {
        printf("ERR ARG\n");
        return 1;
    }
    int limit = 5;
    if (lex_get(cmd, "top") != NULL) {
        int64_t decoded = 0;
        if (!lex_decode_int(cmd, "top", 1, 20, &decoded)) {
            printf("ERR ARG\n");
            return 1;
        }
        limit = (int)decoded;
    }
    Athlete all[MAX_ATHLETES];
    Athlete rows[MAX_ATHLETES];
    int count = reg_all_athletes(registry, all, MAX_ATHLETES);
    int selected = srch_top_k(all, count, limit, sport, rows, MAX_ATHLETES);
    char line[160];
    met_leaderboard_header(selected, line, sizeof(line));
    printf("%s\n", line);
    for (int i = 0; i < selected; i++) {
        met_leaderboard_line(&rows[i], i + 1, line, sizeof(line));
        printf("%s\n", line);
    }
    return 1;
}

static int execute(const LexCommand *cmd, Registry *registry, Journal *journal)
{
    if (strcmp(cmd->command, "EXIT") == 0 || strcmp(cmd->command, "QUIT") == 0) {
        if (cmd->count != 0) {
            printf("ERR ARG\n");
            return 1;
        }
        return 0;
    }
    char out[256];
    StatusCode status = ST_OK;
    if (strcmp(cmd->command, "INIT") == 0) {
        status = ops_init(registry, cmd, out, sizeof(out));
    } else if (strcmp(cmd->command, "PLAN") == 0) {
        status = ops_plan(registry, cmd, out, sizeof(out));
    } else if (strcmp(cmd->command, "COMPLETE") == 0) {
        status = ops_complete(registry, journal, cmd, out, sizeof(out));
    } else if (strcmp(cmd->command, "ROLLBACK") == 0) {
        status = ops_rollback(registry, journal, cmd, out, sizeof(out));
    } else if (strcmp(cmd->command, "INSPECT") == 0) {
        status = ops_inspect(registry, cmd, out, sizeof(out));
    } else if (strcmp(cmd->command, "REPORT") == 0) {
        return handle_report(cmd, registry);
    } else if (strcmp(cmd->command, "LEADERBOARD") == 0) {
        return handle_leaderboard(cmd, registry);
    } else {
        printf("ERR CMD\n");
        return 1;
    }
    if (status == ST_OK) {
        printf("%s\n", out);
    } else {
        printf("ERR %s\n", status_text(status));
    }
    return 1;
}

int main(void)
{
    Registry registry;
    Journal journal;
    reg_init(&registry);
    memset(&journal, 0, sizeof(journal));
    char raw[512];
    while (fgets(raw, sizeof(raw), stdin) != NULL) {
        LexCommand cmd;
        LexResult parsed = lex_parse_line(raw, &cmd);
        if (parsed == LEX_BLANK) {
            continue;
        }
        if (parsed == LEX_SYNTAX) {
            printf("ERR SYNTAX\n");
            continue;
        }
        if (!execute(&cmd, &registry, &journal)) {
            break;
        }
    }
    return 0;
}
