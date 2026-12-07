#include "common.h"

static const char *INIT_KEYS[] = {"budget", "deadline"};
static const char *ROLE_KEYS[] = {"name", "skill", "rate"};
static const char *ASSIGN_KEYS[] = {"id", "role", "effort", "priority", "dep"};
static const char *ADVANCE_KEYS[] = {"ticks"};
static const char *UNDO_KEYS[] = {"steps"};
static const char *FILTER_KEYS[] = {"status", "role", "id", "min_priority",
                                    "effort_min", "effort_max", "sort"};

static bool optional_int(const ArgMap *args, const char *key, int64_t low,
                         int64_t high, int64_t *out) {
    const char *value = lex_find_arg(args, key);
    if (value == NULL) {
        *out = low;
        return true;
    }
    return lex_parse_int(value, low, high, out);
}

static void print_error(const char *command, const char *code) {
    printf("ERR %s %s\n", command, code);
}

void ops_init(State *state, Journal *journal, char **tokens, int count) {
    ArgMap args;
    int64_t budget;
    int64_t deadline;
    if (!lex_collect_args(tokens, count, INIT_KEYS, 2, &args) ||
        !lex_require(&args, INIT_KEYS, 2)) {
        print_error("INIT", "ARG");
        return;
    }
    if (!lex_parse_int(lex_find_arg(&args, "budget"), 1, 1000000000LL, &budget) ||
        !lex_parse_int(lex_find_arg(&args, "deadline"), 1, 1000, &deadline)) {
        print_error("INIT", "ARG");
        return;
    }
    if (reg_has_project(state)) {
        print_error("INIT", "EXISTS");
        return;
    }
    jrn_capture(journal, state);
    reg_reset(state, dom_project(budget, deadline));
    printf("OK INIT budget=%lld deadline=%lld\n",
           (long long)budget, (long long)deadline);
}

void ops_role(State *state, Journal *journal, char **tokens, int count) {
    ArgMap args;
    int64_t skill;
    int64_t rate;
    if (!lex_collect_args(tokens, count, ROLE_KEYS, 3, &args) ||
        !lex_require(&args, ROLE_KEYS, 3)) {
        print_error("ROLE", "ARG");
        return;
    }
    const char *name = lex_find_arg(&args, "name");
    if (!lex_valid_name(name) ||
        !lex_parse_int(lex_find_arg(&args, "skill"), 1, 20, &skill) ||
        !lex_parse_int(lex_find_arg(&args, "rate"), 0, 100, &rate)) {
        print_error("ROLE", "ARG");
        return;
    }
    if (!reg_has_project(state)) {
        print_error("ROLE", "INIT");
        return;
    }
    if (reg_role(state, name) != NULL) {
        print_error("ROLE", "EXISTS");
        return;
    }
    jrn_capture(journal, state);
    reg_add_role(state, dom_role(name, skill, rate));
    printf("OK ROLE name=%s skill=%lld rate=%lld\n", name,
           (long long)skill, (long long)rate);
}

void ops_assign(State *state, Journal *journal, char **tokens, int count) {
    ArgMap args;
    int64_t effort;
    int64_t priority;
    if (!lex_collect_args(tokens, count, ASSIGN_KEYS, 5, &args) ||
        !lex_require(&args, ASSIGN_KEYS, 4)) {
        print_error("ASSIGN", "ARG");
        return;
    }
    const char *tid = lex_find_arg(&args, "id");
    const char *role_name = lex_find_arg(&args, "role");
    const char *dep_value = lex_find_arg(&args, "dep");
    if (dep_value == NULL) {
        dep_value = "-";
    }
    if (!lex_valid_name(tid) || !lex_valid_name(role_name) ||
        !lex_parse_int(lex_find_arg(&args, "effort"), 1, 1000, &effort) ||
        !lex_parse_int(lex_find_arg(&args, "priority"), 1, 5, &priority)) {
        print_error("ASSIGN", "ARG");
        return;
    }
    if (!reg_has_project(state)) {
        print_error("ASSIGN", "INIT");
        return;
    }
    if (reg_task(state, tid) != NULL) {
        print_error("ASSIGN", "ID");
        return;
    }
    if (reg_role(state, role_name) == NULL) {
        print_error("ASSIGN", "ROLE");
        return;
    }
    if (strcmp(dep_value, "-") != 0) {
        if (!lex_valid_name(dep_value) || strcmp(dep_value, tid) == 0 ||
            reg_task(state, dep_value) == NULL) {
            print_error("ASSIGN", "DEP");
            return;
        }
    } else {
        dep_value = "";
    }
    jrn_capture(journal, state);
    reg_add_task(state, dom_task(tid, role_name, effort, priority, dep_value));
    printf("OK ASSIGN id=%s role=%s effort=%lld priority=%lld dep=%s\n",
           tid, role_name, (long long)effort, (long long)priority,
           dep_value[0] == '\0' ? "-" : dep_value);
}

static void run_tick(State *state, int64_t tick_number) {
    int64_t used[PA_MAX_ROLES] = {0};
    Task *eligible[PA_MAX_TASKS];
    int eligible_count = 0;
    for (int i = 0; i < state->task_count; i++) {
        Task *task = &state->tasks[i];
        if (!task->done && dom_dependency_ready(state, task)) {
            eligible[eligible_count++] = task;
        }
    }
    for (int i = 1; i < eligible_count; i++) {
        Task *key = eligible[i];
        int j = i - 1;
        while (j >= 0 &&
               (eligible[j]->priority < key->priority ||
                (eligible[j]->priority == key->priority &&
                 strcmp(eligible[j]->tid, key->tid) > 0))) {
            eligible[j + 1] = eligible[j];
            j--;
        }
        eligible[j + 1] = key;
    }
    for (int i = 0; i < eligible_count; i++) {
        Task *task = eligible[i];
        Role *role = reg_role(state, task->role);
        int role_index = (int)(role - state->roles);
        int64_t available = role->skill - used[role_index];
        if (available <= 0) {
            continue;
        }
        int64_t affordable = task->remaining;
        if (role->rate > 0) {
            affordable = (state->project.budget - state->project.spent) / role->rate;
        }
        if (affordable < 0) {
            affordable = 0;
        }
        int64_t units = available;
        if (task->remaining < units) {
            units = task->remaining;
        }
        if (affordable < units) {
            units = affordable;
        }
        if (units <= 0) {
            continue;
        }
        task->remaining -= units;
        used[role_index] += units;
        role->worked += units;
        state->project.spent += units * role->rate;
        if (task->remaining == 0) {
            task->done = true;
            task->done_at = tick_number;
        }
    }
}

void ops_advance(State *state, Journal *journal, char **tokens, int count) {
    ArgMap args;
    int64_t ticks;
    if (!lex_collect_args(tokens, count, ADVANCE_KEYS, 1, &args) ||
        !lex_require(&args, ADVANCE_KEYS, 1)) {
        print_error("ADVANCE", "ARG");
        return;
    }
    if (!lex_parse_int(lex_find_arg(&args, "ticks"), 1, 100, &ticks)) {
        print_error("ADVANCE", "ARG");
        return;
    }
    if (!reg_has_project(state)) {
        print_error("ADVANCE", "INIT");
        return;
    }
    jrn_capture(journal, state);
    for (int64_t offset = 0; offset < ticks; offset++) {
        run_tick(state, state->project.elapsed + 1);
        state->project.elapsed++;
    }
    Counts counts;
    reg_counts(state, &counts);
    printf("OK ADVANCE elapsed=%lld/%lld spent=%lld/%lld done=%lld/%lld\n",
           (long long)state->project.elapsed, (long long)state->project.deadline,
           (long long)state->project.spent, (long long)state->project.budget,
           (long long)counts.done, (long long)counts.total);
}

void ops_undo(State *state, Journal *journal, char **tokens, int count) {
    ArgMap args;
    int64_t steps = 1;
    if (!lex_collect_args(tokens, count, UNDO_KEYS, 1, &args)) {
        print_error("UNDO", "ARG");
        return;
    }
    const char *step_text = lex_find_arg(&args, "steps");
    if (step_text != NULL && !lex_parse_int(step_text, 1, 1000, &steps)) {
        print_error("UNDO", "ARG");
        return;
    }
    if (jrn_depth(journal) == 0) {
        print_error("UNDO", "EMPTY");
        return;
    }
    if (!jrn_can_restore(journal, steps)) {
        print_error("UNDO", "RANGE");
        return;
    }
    State restored;
    jrn_restore(journal, steps, &restored);
    *state = restored;
    int64_t elapsed = restored.has_project ? restored.project.elapsed : 0;
    printf("OK UNDO steps=%lld elapsed=%lld\n", (long long)steps,
           (long long)elapsed);
}

void ops_filter(State *state, Journal *journal, char **tokens, int count) {
    (void)journal;
    ArgMap args;
    if (!lex_collect_args(tokens, count, FILTER_KEYS, 7, &args)) {
        print_error("FILTER", "ARG");
        return;
    }
    const char *status = lex_find_arg(&args, "status");
    const char *role_name = lex_find_arg(&args, "role");
    const char *tid = lex_find_arg(&args, "id");
    const char *sort_key = lex_find_arg(&args, "sort");
    int64_t min_priority;
    int64_t effort_min;
    int64_t effort_max;
    if (status == NULL) status = "all";
    if (role_name == NULL) role_name = "";
    if (tid == NULL) tid = "";
    if (sort_key == NULL) sort_key = "priority";
    if (!dom_valid_status(status) ||
        !optional_int(&args, "min_priority", 1, 5, &min_priority) ||
        !optional_int(&args, "effort_min", 0, 1000, &effort_min) ||
        !optional_int(&args, "effort_max", 0, 1000, &effort_max) ||
        effort_min > effort_max ||
        (role_name[0] != '\0' && !lex_valid_name(role_name)) ||
        (tid[0] != '\0' && !lex_valid_name(tid))) {
        print_error("FILTER", "ARG");
        return;
    }
    if (strcmp(sort_key, "priority") != 0 && strcmp(sort_key, "id") != 0 &&
        strcmp(sort_key, "remaining") != 0 && strcmp(sort_key, "status") != 0) {
        print_error("FILTER", "ARG");
        return;
    }
    if (!reg_has_project(state)) {
        print_error("FILTER", "INIT");
        return;
    }
    Task found[PA_MAX_TASKS];
    int found_count = srch_filter(state, status, role_name, tid, min_priority,
                                  effort_min, effort_max, sort_key, found);
    printf("OK FILTER count=%d\n", found_count);
    for (int i = 0; i < found_count; i++) {
        srch_print(state, &found[i]);
    }
    printf("END\n");
}

void ops_report(State *state, Journal *journal, char **tokens, int count) {
    (void)journal;
    ArgMap args;
    if (!lex_collect_args(tokens, count, NULL, 0, &args)) {
        print_error("REPORT", "ARG");
        return;
    }
    if (!reg_has_project(state)) {
        print_error("REPORT", "INIT");
        return;
    }
    met_report(state);
}
