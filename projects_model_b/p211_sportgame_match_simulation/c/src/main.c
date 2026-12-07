#include "common.h"

void out_add_line(OutBuf *out, const char *text) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    snprintf(out->lines[out->count], MAX_OUT_TEXT, "%s", text);
    out->count += 1;
}

bool cli_init(Cli *cli) {
    bool ok = reg_init(&cli->registry);
    ok = jrn_init(&cli->journal) && ok;
    return ok;
}

void cli_free(Cli *cli) {
    reg_free(&cli->registry);
    jrn_free(&cli->journal);
}

static void handle_init(Cli *cli, const Request *request, OutBuf *out) {
    static const char *keys[] = {"id", "home", "away", "venue", "weather", "seed"};
    char mid[MAX_ID_LEN + 1];
    const char *home;
    const char *away;
    const char *venue;
    const char *weather;
    int64_t seed = 0;
    DomMatch match;
    DomSnapshot snapshot;
    char line[MAX_OUT_TEXT];
    if (!lex_only(request, keys, 6)) {
        out_add_line(out, "ERR SYNTAX");
        return;
    }
    if (!lex_require(request, keys, 6)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    home = lex_get(request, "home");
    away = lex_get(request, "away");
    venue = lex_get(request, "venue");
    weather = lex_get(request, "weather");
    if (!lex_parse_id(lex_get(request, "id"), mid, sizeof(mid)) ||
        !lex_is_name(home) || !lex_is_name(away)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (!dom_valid_venue(venue) || !dom_valid_weather(weather)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (!lex_parse_int(lex_get(request, "seed"), -MAX_SEED, MAX_SEED, &seed)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (reg_contains(&cli->registry, mid)) {
        out_add_line(out, "ERR DUP");
        return;
    }
    dom_match_init(&match, mid, home, away, venue, weather, seed);
    if (!reg_add(&cli->registry, &match)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    snapshot = dom_snapshot(&match);
    jrn_push(&cli->journal, mid, &snapshot);
    snprintf(line, sizeof(line),
             "OK INIT %s home=%s away=%s venue=%s weather=%s seed=%" PRId64,
             mid, home, away, venue, weather, seed);
    out_add_line(out, line);
}

static void handle_act(Cli *cli, const Request *request, OutBuf *out) {
    static const char *keys[] = {"id", "side", "type"};
    char mid[MAX_ID_LEN + 1];
    DomMatch *match;
    const char *side_text;
    const char *kind_text;
    char result[24];
    int side;
    int kind;
    char line[MAX_OUT_TEXT];
    if (!lex_only(request, keys, 3)) {
        out_add_line(out, "ERR SYNTAX");
        return;
    }
    if (!lex_require(request, keys, 3)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (!lex_parse_id(lex_get(request, "id"), mid, sizeof(mid))) {
        out_add_line(out, "ERR ARG");
        return;
    }
    match = reg_get(&cli->registry, mid);
    if (match == NULL) {
        out_add_line(out, "ERR NOTFOUND");
        return;
    }
    side_text = lex_get(request, "side");
    kind_text = lex_get(request, "type");
    side = dom_side_index(side_text);
    kind = dom_kind_index(kind_text);
    if (side < 0 || kind < 0) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (ops_act(match, &cli->journal, side, kind, result, sizeof(result)) != ST_OK) {
        out_add_line(out, "ERR ARG");
        return;
    }
    snprintf(line, sizeof(line),
             "OK ACT %s t=%" PRId64 " side=%s type=%s result=%s"
             " score=%" PRId64 "-%" PRId64,
             mid, match->tick, side_text, kind_text, result,
             match->score[0], match->score[1]);
    out_add_line(out, line);
}

static void handle_undo(Cli *cli, const Request *request, OutBuf *out) {
    static const char *keys[] = {"id", "count"};
    char mid[MAX_ID_LEN + 1];
    DomMatch *match;
    const char *count_text;
    int64_t parsed = 1;
    int count = 1;
    int applied;
    char line[MAX_OUT_TEXT];
    if (!lex_only(request, keys, 2)) {
        out_add_line(out, "ERR SYNTAX");
        return;
    }
    if (!lex_require(request, keys, 1)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (!lex_parse_id(lex_get(request, "id"), mid, sizeof(mid))) {
        out_add_line(out, "ERR ARG");
        return;
    }
    match = reg_get(&cli->registry, mid);
    if (match == NULL) {
        out_add_line(out, "ERR NOTFOUND");
        return;
    }
    count_text = lex_get(request, "count");
    if (count_text != NULL) {
        if (!lex_parse_int(count_text, 1, MAX_UNDO, &parsed)) {
            out_add_line(out, "ERR ARG");
            return;
        }
        count = (int)parsed;
    }
    applied = ops_undo(match, &cli->journal, count);
    if (applied == 0) {
        out_add_line(out, "ERR EMPTY");
        return;
    }
    snprintf(line, sizeof(line),
             "OK UNDO %s t=%" PRId64 " undone=%d score=%" PRId64 "-%" PRId64,
             mid, match->tick, applied, match->score[0], match->score[1]);
    out_add_line(out, line);
}

static void handle_lookup(Cli *cli, const Request *request, OutBuf *out,
                          bool scores) {
    static const char *keys[] = {"id"};
    char mid[MAX_ID_LEN + 1];
    DomMatch *match;
    char line[MAX_OUT_TEXT];
    if (!lex_only(request, keys, 1)) {
        out_add_line(out, "ERR SYNTAX");
        return;
    }
    if (!lex_require(request, keys, 1)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (!lex_parse_id(lex_get(request, "id"), mid, sizeof(mid))) {
        out_add_line(out, "ERR ARG");
        return;
    }
    match = reg_get(&cli->registry, mid);
    if (match == NULL) {
        out_add_line(out, "ERR NOTFOUND");
        return;
    }
    if (scores) {
        met_score(match, line, sizeof(line));
    } else {
        met_state(match, line, sizeof(line));
    }
    out_add_line(out, line);
}

static void handle_board(Cli *cli, const Request *request, OutBuf *out) {
    static const char *keys[] = {"sort", "limit"};
    DomMatch *ordered[128];
    SortKey key = SORT_PTS;
    int64_t parsed_limit = 3;
    int limit = 3;
    int count;
    const char *sort_text = lex_get(request, "sort");
    const char *limit_text = lex_get(request, "limit");
    if (!lex_only(request, keys, 2)) {
        out_add_line(out, "ERR SYNTAX");
        return;
    }
    if (sort_text != NULL && !srch_parse_sort(sort_text, &key)) {
        out_add_line(out, "ERR ARG");
        return;
    }
    if (limit_text != NULL) {
        if (!lex_parse_int(limit_text, 1, MAX_LIMIT, &parsed_limit)) {
            out_add_line(out, "ERR ARG");
            return;
        }
        limit = (int)parsed_limit;
    }
    count = reg_order(&cli->registry, ordered, 128);
    srch_leaderboard(ordered, count, key, limit, out);
}

static void dispatch(Cli *cli, const char *line, OutBuf *out, bool *stop) {
    Request request;
    *stop = false;
    if (!lex_parse(line, &request)) {
        out_add_line(out, "ERR SYNTAX");
        return;
    }
    if (strcmp(request.command, "EXIT") == 0 ||
        strcmp(request.command, "QUIT") == 0) {
        *stop = true;
    } else if (strcmp(request.command, "INIT") == 0) {
        handle_init(cli, &request, out);
    } else if (strcmp(request.command, "ACT") == 0) {
        handle_act(cli, &request, out);
    } else if (strcmp(request.command, "UNDO") == 0) {
        handle_undo(cli, &request, out);
    } else if (strcmp(request.command, "STATE") == 0) {
        handle_lookup(cli, &request, out, false);
    } else if (strcmp(request.command, "SCORE") == 0) {
        handle_lookup(cli, &request, out, true);
    } else if (strcmp(request.command, "LEADERBOARD") == 0) {
        handle_board(cli, &request, out);
    } else {
        out_add_line(out, "ERR SYNTAX");
    }
}

void cli_run(Cli *cli) {
    char line[MAX_LINE];
    while (fgets(line, sizeof(line), stdin) != NULL) {
        bool blank = true;
        int index;
        OutBuf out;
        bool stop = false;
        out.count = 0;
        for (index = 0; line[index] != '\0'; ++index) {
            if (!isspace((unsigned char)line[index])) {
                blank = false;
                break;
            }
        }
        if (blank) {
            continue;
        }
        dispatch(cli, line, &out, &stop);
        for (index = 0; index < out.count; ++index) {
            printf("%s\n", out.lines[index]);
        }
        if (stop) {
            break;
        }
    }
}

int main(void) {
    Cli cli;
    if (!cli_init(&cli)) {
        return 1;
    }
    cli_run(&cli);
    cli_free(&cli);
    return 0;
}
