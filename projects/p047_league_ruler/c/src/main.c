#include "app.h"

static void fail(const char *code)
{
    printf("ERR %s\n", code);
}

static bool mutation_allowed(const State *state, const History *history)
{
    if (!state->initialized) {
        fail("NO_INIT");
        return false;
    }
    if (history->count >= LR_MAX_OPS) {
        fail("LIMIT");
        return false;
    }
    return true;
}

static void set_kind(Operation *op, const char *kind)
{
    memset(op, 0, sizeof(Operation));
    snprintf(op->kind, sizeof(op->kind), "%s", kind);
}

static void do_init(State *state, History *history, char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX],
                    int count)
{
    long long budget;
    long long cap;
    if (count != 3) {
        fail("ARG");
        return;
    }
    if (!parse_uint(tokens[1], LR_MAX_INT, &budget)
            || !parse_uint(tokens[2], LR_MAX_INT, &cap)) {
        fail("ARG");
        return;
    }
    state->budget = budget;
    state->base_budget = budget;
    state->wage_cap = cap;
    state->initialized = 1;
    state_reset(state);
    history->count = 0;
    printf("OK INIT budget=%lld wage_cap=%lld\n", budget, cap);
}

static void do_team(State *state, History *history,
                    char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count)
{
    long long team_value;
    long long market_value;
    int team_id;
    int market;
    const char *error;
    Operation op;
    const Team *team;
    if (count != 4) {
        fail("ARG");
        return;
    }
    if (!parse_uint(tokens[1], 999, &team_value)
            || !parse_uint(tokens[3], 5, &market_value)
            || market_value < 1 || !valid_name(tokens[2])) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, history)) {
        return;
    }
    team_id = (int)team_value;
    market = (int)market_value;
    error = create_team(state, team_id, tokens[2], market);
    if (error != NULL) {
        fail(error);
        return;
    }
    set_kind(&op, "TEAM");
    op.p1 = team_id;
    op.p2 = market;
    snprintf(op.name, sizeof(op.name), "%s", tokens[2]);
    history_record(history, &op);
    team = find_team_const(state, team_id);
    printf("OK TEAM id=%d name=%s market=%d fanbase=%lld\n",
           team_id, tokens[2], market, team->fanbase);
}

static void do_sign(State *state, History *history,
                    char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count)
{
    long long pid_value;
    long long tid_value;
    long long rating_value;
    long long salary;
    int pid;
    int tid;
    int rating;
    const char *error;
    Operation op;
    if (count != 7) {
        fail("ARG");
        return;
    }
    if (!parse_uint(tokens[1], 9999, &pid_value)
            || !parse_uint(tokens[2], 999, &tid_value)
            || !parse_uint(tokens[5], 100, &rating_value)
            || !parse_uint(tokens[6], LR_MAX_INT, &salary)
            || rating_value < 1 || !valid_name(tokens[3])
            || !valid_role(tokens[4])) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, history)) {
        return;
    }
    pid = (int)pid_value;
    tid = (int)tid_value;
    rating = (int)rating_value;
    error = sign_player(state, pid, tid, tokens[3], tokens[4], rating, salary);
    if (error != NULL) {
        fail(error);
        return;
    }
    set_kind(&op, "SIGN");
    op.p1 = pid;
    op.p2 = tid;
    op.p3 = rating;
    op.amount = salary;
    snprintf(op.name, sizeof(op.name), "%s", tokens[3]);
    snprintf(op.role, sizeof(op.role), "%s", tokens[4]);
    history_record(history, &op);
    printf("OK SIGN id=%d team=%d role=%s rating=%d salary=%lld "
           "budget=%lld wage_bill=%lld\n", pid, tid, tokens[4], rating,
           salary, state->budget, state->wage_bill);
}

static void do_match(State *state, History *history,
                     char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count)
{
    long long home_value;
    long long away_value;
    long long hg_value;
    long long ag_value;
    int home;
    int away;
    int hg;
    int ag;
    long long revenue_before;
    long long revenue;
    const char *error;
    Operation op;
    if (count != 5) {
        fail("ARG");
        return;
    }
    if (!parse_uint(tokens[1], 999, &home_value)
            || !parse_uint(tokens[2], 999, &away_value)
            || !parse_uint(tokens[3], 99, &hg_value)
            || !parse_uint(tokens[4], 99, &ag_value)) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, history)) {
        return;
    }
    home = (int)home_value;
    away = (int)away_value;
    hg = (int)hg_value;
    ag = (int)ag_value;
    revenue_before = state->revenue;
    error = record_match(state, home, away, hg, ag);
    if (error != NULL) {
        fail(error);
        return;
    }
    set_kind(&op, "MATCH");
    op.p1 = home;
    op.p2 = away;
    op.p3 = hg;
    op.p4 = ag;
    history_record(history, &op);
    revenue = state->revenue - revenue_before;
    printf("OK MATCH home=%d away=%d score=%d-%d revenue=%lld budget=%lld\n",
           home, away, hg, ag, revenue, state->budget);
}

static void do_update(State *state, History *history,
                      char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count)
{
    long long pid_value;
    long long rating_value;
    long long salary;
    int pid;
    int rating;
    const char *error;
    Operation op;
    if (count != 4) {
        fail("ARG");
        return;
    }
    if (!parse_uint(tokens[1], 9999, &pid_value)
            || !parse_uint(tokens[2], 100, &rating_value)
            || !parse_uint(tokens[3], LR_MAX_INT, &salary)
            || rating_value < 1) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, history)) {
        return;
    }
    pid = (int)pid_value;
    rating = (int)rating_value;
    error = update_player(state, pid, rating, salary);
    if (error != NULL) {
        fail(error);
        return;
    }
    set_kind(&op, "UPDATE");
    op.p1 = pid;
    op.p3 = rating;
    op.amount = salary;
    history_record(history, &op);
    printf("OK UPDATE id=%d rating=%d salary=%lld budget=%lld wage_bill=%lld\n",
           pid, rating, salary, state->budget, state->wage_bill);
}

static void do_release(State *state, History *history,
                       char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count)
{
    long long pid_value;
    int pid;
    const char *error;
    Operation op;
    if (count != 2) {
        fail("ARG");
        return;
    }
    if (!parse_uint(tokens[1], 9999, &pid_value)) {
        fail("ARG");
        return;
    }
    if (!mutation_allowed(state, history)) {
        return;
    }
    pid = (int)pid_value;
    error = release_player(state, pid);
    if (error != NULL) {
        fail(error);
        return;
    }
    set_kind(&op, "RELEASE");
    op.p1 = pid;
    history_record(history, &op);
    printf("OK RELEASE id=%d budget=%lld wage_bill=%lld\n",
           pid, state->budget, state->wage_bill);
}

static void do_undo(State *state, History *history,
                    char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count)
{
    long long undo_value;
    int undo_count;
    const char *error;
    if (count != 2) {
        fail("ARG");
        return;
    }
    if (!parse_uint(tokens[1], LR_MAX_OPS, &undo_value) || undo_value < 1) {
        fail("ARG");
        return;
    }
    undo_count = (int)undo_value;
    error = history_undo(state, history, undo_count);
    if (error != NULL) {
        fail(error);
        return;
    }
    printf("OK UNDO n=%d remaining=%d budget=%lld\n",
           undo_count, history->count, state->budget);
}

static void do_query(State *state, char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count)
{
    if (!state->initialized) {
        fail("NO_INIT");
        return;
    }
    if (count < 2) {
        fail("ARG");
        return;
    }
    if (strcmp(tokens[1], "TEAM") == 0) {
        long long team_value;
        if (count != 3) {
            fail("ARG");
            return;
        }
        if (!parse_uint(tokens[2], 999, &team_value)) {
            fail("ARG");
            return;
        }
        if (!query_team(state, (int)team_value)) {
            fail("NOT_FOUND");
        }
        return;
    }
    if (strcmp(tokens[1], "PLAYERS") == 0) {
        int team_id = -1;
        const char *role = NULL;
        if (count != 4) {
            fail("ARG");
            return;
        }
        if (strcmp(tokens[2], "ALL") != 0) {
            long long team_value;
            if (!parse_uint(tokens[2], 999, &team_value)) {
                fail("ARG");
                return;
            }
            team_id = (int)team_value;
            if (find_team_const(state, team_id) == NULL) {
                fail("NOT_FOUND");
                return;
            }
        }
        if (strcmp(tokens[3], "ALL") != 0) {
            if (!valid_role(tokens[3])) {
                fail("ARG");
                return;
            }
            role = tokens[3];
        }
        query_players(state, team_id, role);
        return;
    }
    if (strcmp(tokens[1], "STANDINGS") == 0) {
        if (count != 2) {
            fail("ARG");
            return;
        }
        query_standings(state);
        return;
    }
    if (strcmp(tokens[1], "TOP") == 0) {
        long long limit_value;
        if (count != 3) {
            fail("ARG");
            return;
        }
        if (!parse_uint(tokens[2], 1000, &limit_value)) {
            fail("ARG");
            return;
        }
        query_top(state, (int)limit_value);
        return;
    }
    fail("ARG");
}

static void do_stats(const State *state)
{
    if (!state->initialized) {
        fail("NO_INIT");
        return;
    }
    print_stats(state);
}

static bool execute(char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX], int count,
                    State *state, History *history)
{
    if (strcmp(tokens[0], "QUIT") == 0) {
        if (count != 1) {
            fail("ARG");
            return false;
        }
        return true;
    }
    if (strcmp(tokens[0], "INIT") == 0) {
        do_init(state, history, tokens, count);
    } else if (strcmp(tokens[0], "TEAM") == 0) {
        do_team(state, history, tokens, count);
    } else if (strcmp(tokens[0], "SIGN") == 0) {
        do_sign(state, history, tokens, count);
    } else if (strcmp(tokens[0], "MATCH") == 0) {
        do_match(state, history, tokens, count);
    } else if (strcmp(tokens[0], "UPDATE") == 0) {
        do_update(state, history, tokens, count);
    } else if (strcmp(tokens[0], "RELEASE") == 0) {
        do_release(state, history, tokens, count);
    } else if (strcmp(tokens[0], "UNDO") == 0) {
        do_undo(state, history, tokens, count);
    } else if (strcmp(tokens[0], "QUERY") == 0) {
        do_query(state, tokens, count);
    } else if (strcmp(tokens[0], "STATS") == 0) {
        if (count != 1) {
            fail("ARG");
        } else {
            do_stats(state);
        }
    } else {
        fail("SYNTAX");
    }
    return false;
}

int main(void)
{
    State state;
    History history;
    char line[512];
    char tokens[LR_MAX_TOKENS][LR_TOKEN_MAX];
    memset(&state, 0, sizeof(State));
    memset(&history, 0, sizeof(History));
    while (fgets(line, sizeof(line), stdin) != NULL) {
        size_t length = strlen(line);
        int count;
        while (length > 0 && (line[length - 1] == '\n' || line[length - 1] == '\r')) {
            line[length - 1] = '\0';
            length -= 1;
        }
        count = split_tokens(line, tokens);
        if (count == 0) {
            continue;
        }
        if (execute(tokens, count, &state, &history)) {
            break;
        }
    }
    return 0;
}
