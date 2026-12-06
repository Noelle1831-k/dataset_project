#include "app.h"

#define PM_BUDGET_MAX 1000000000
#define PM_COST_MAX 1000000
#define PM_COST_MIN 1
#define PM_DEADLINE_MAX 100000
#define PM_PRIORITY_MAX 5
#define PM_UNITS_MAX 100
#define PM_TICK_MAX 10000
#define PM_RANK_MAX 1000
#define PM_RANK_CAP PM_MAX_PROJECTS

static int fail(const char *code) {
    printf("%s\n", code);
    return 0;
}

static void upper_word(char *word) {
    int index = 0;
    while (word[index] != '\0') {
        if (word[index] >= 'a' && word[index] <= 'z') {
            word[index] = (char)(word[index] - 32);
        }
        index += 1;
    }
}

static int cmd_init(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    int budget = 0;
    if (!pm_arity(count, 2)) {
        return fail("ERR ARG");
    }
    if (!parse_range(tokens[1], 0, PM_BUDGET_MAX, &budget)) {
        return fail("ERR ARG");
    }
    state_reset(state, budget);
    printf("OK INIT budget=%d tick=0\n", budget);
    return 0;
}

static int cmd_add(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    int cost = 0;
    int deadline = 0;
    int priority = 0;
    const char *error;
    if (!pm_arity(count, 5)) {
        return fail("ERR ARG");
    }
    if (!valid_id(tokens[1])) {
        return fail("ERR ID");
    }
    if (!parse_range(tokens[2], PM_COST_MIN, PM_COST_MAX, &cost)) {
        return fail("ERR ARG");
    }
    if (!parse_range(tokens[3], 1, PM_DEADLINE_MAX, &deadline)) {
        return fail("ERR ARG");
    }
    if (!parse_range(tokens[4], 1, PM_PRIORITY_MAX, &priority)) {
        return fail("ERR ARG");
    }
    error = add_project(state, tokens[1], cost, deadline, priority);
    if (error != NULL) {
        return fail(error);
    }
    printf("OK ADD %s cost=%d deadline=%d priority=%d\n", tokens[1], cost, deadline, priority);
    return 0;
}

static int cmd_alloc(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    int units = 0;
    const char *error;
    if (!pm_arity(count, 3)) {
        return fail("ERR ARG");
    }
    if (!valid_id(tokens[1])) {
        return fail("ERR ID");
    }
    if (!parse_range(tokens[2], 0, PM_UNITS_MAX, &units)) {
        return fail("ERR ARG");
    }
    error = alloc_project(state, tokens[1], units);
    if (error != NULL) {
        return fail(error);
    }
    printf("OK ALLOC %s units=%d\n", tokens[1], units);
    return 0;
}

static int cmd_tick(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    int steps = 0;
    if (!pm_arity(count, 2)) {
        return fail("ERR ARG");
    }
    if (!parse_range(tokens[1], 1, PM_TICK_MAX, &steps)) {
        return fail("ERR ARG");
    }
    if (!state->initialized) {
        return fail("ERR STATE");
    }
    advance_ticks(state, steps);
    printf("OK TICK tick=%d\n", state->tick);
    return 0;
}

static int cmd_drop(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    Project *project;
    int refund;
    const char *error;
    if (!pm_arity(count, 2)) {
        return fail("ERR ARG");
    }
    if (!valid_id(tokens[1])) {
        return fail("ERR ID");
    }
    project = state_find(state, tokens[1]);
    if (project == NULL) {
        return fail("ERR NOENT");
    }
    refund = project->cost;
    error = drop_project(state, tokens[1]);
    if (error != NULL) {
        return fail(error);
    }
    printf("OK DROP %s refund=%d\n", tokens[1], refund);
    return 0;
}

static int cmd_undo(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    (void)tokens;
    if (!pm_arity(count, 1)) {
        return fail("ERR ARG");
    }
    if (!history_undo(state)) {
        return fail("ERR EMPTY");
    }
    printf("OK UNDO tick=%d projects=%d\n", state->tick, state_live_count(state));
    return 0;
}

static int cmd_rank(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    Project *rows[PM_RANK_CAP];
    int limit = 0;
    int found;
    int index = 0;
    if (!pm_arity(count, 2)) {
        return fail("ERR ARG");
    }
    if (!parse_range(tokens[1], 0, PM_RANK_MAX, &limit)) {
        return fail("ERR ARG");
    }
    found = top_k(state, limit, rows, PM_RANK_CAP);
    printf("RANK %d count=%d\n", limit, found);
    while (index < found) {
        Project *project = rows[index];
        printf("%d %s score=%d progress=%d status=%s\n",
               index + 1, project->id, score_of(project),
               project->progress, status_name(project->status));
        index += 1;
    }
    return 0;
}

static int cmd_stats(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    char buffer[512];
    (void)tokens;
    if (!pm_arity(count, 1)) {
        return fail("ERR ARG");
    }
    stats_line(state, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    return 0;
}

static int cmd_state(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    char buffer[512];
    Project *project;
    if (!pm_arity(count, 2)) {
        return fail("ERR ARG");
    }
    if (!valid_id(tokens[1])) {
        return fail("ERR ID");
    }
    project = state_find(state, tokens[1]);
    if (project == NULL) {
        return fail("ERR NOENT");
    }
    project_line(project, buffer, sizeof(buffer));
    printf("%s\n", buffer);
    return 0;
}

int dispatch(State *state, char tokens[][PM_TOKEN_LEN], int count) {
    char word[PM_TOKEN_LEN];
    strncpy(word, tokens[0], PM_TOKEN_LEN - 1);
    word[PM_TOKEN_LEN - 1] = '\0';
    upper_word(word);
    if (strcmp(word, "QUIT") == 0 || strcmp(word, "EOF") == 0) {
        return 1;
    }
    if (strcmp(word, "INIT") == 0) {
        return cmd_init(state, tokens, count);
    }
    if (strcmp(word, "ADD") == 0) {
        return cmd_add(state, tokens, count);
    }
    if (strcmp(word, "ALLOC") == 0) {
        return cmd_alloc(state, tokens, count);
    }
    if (strcmp(word, "TICK") == 0) {
        return cmd_tick(state, tokens, count);
    }
    if (strcmp(word, "DROP") == 0) {
        return cmd_drop(state, tokens, count);
    }
    if (strcmp(word, "UNDO") == 0) {
        return cmd_undo(state, tokens, count);
    }
    if (strcmp(word, "RANK") == 0) {
        return cmd_rank(state, tokens, count);
    }
    if (strcmp(word, "STATS") == 0) {
        return cmd_stats(state, tokens, count);
    }
    if (strcmp(word, "STATE") == 0) {
        return cmd_state(state, tokens, count);
    }
    return fail("ERR CMD");
}

int main(void) {
    static State state;
    char line[PM_LINE_LEN];
    char tokens[PM_MAX_TOKENS][PM_TOKEN_LEN];
    state_init(&state);
    while (fgets(line, PM_LINE_LEN, stdin) != NULL) {
        int count = tokenize_line(line, tokens);
        if (count == 0) {
            continue;
        }
        if (dispatch(&state, tokens, count)) {
            break;
        }
    }
    return 0;
}
