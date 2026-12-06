#include "app.h"

static void grow_expenses(State *state) {
    if (state->expense_count < state->expense_cap) {
        return;
    }
    int cap = state->expense_cap == 0 ? 16 : state->expense_cap * 2;
    Expense *grown = realloc(state->expenses, sizeof(Expense) * (size_t)cap);
    if (grown == NULL) {
        exit(1);
    }
    state->expenses = grown;
    state->expense_cap = cap;
}

static void grow_goals(State *state) {
    if (state->goal_count < state->goal_cap) {
        return;
    }
    int cap = state->goal_cap == 0 ? 16 : state->goal_cap * 2;
    Goal *grown = realloc(state->goals, sizeof(Goal) * (size_t)cap);
    if (grown == NULL) {
        exit(1);
    }
    state->goals = grown;
    state->goal_cap = cap;
}

static void grow_budgets(State *state) {
    if (state->budget_count < state->budget_cap) {
        return;
    }
    int cap = state->budget_cap == 0 ? 16 : state->budget_cap * 2;
    Budget *grown = realloc(state->budgets, sizeof(Budget) * (size_t)cap);
    if (grown == NULL) {
        exit(1);
    }
    state->budgets = grown;
    state->budget_cap = cap;
}

void state_init(State *state) {
    state->initialized = 0;
    state->balance = 0;
    state->expenses = NULL;
    state->expense_count = 0;
    state->expense_cap = 0;
    state->budgets = NULL;
    state->budget_count = 0;
    state->budget_cap = 0;
    state->goals = NULL;
    state->goal_count = 0;
    state->goal_cap = 0;
}

void state_free(State *state) {
    free(state->expenses);
    free(state->budgets);
    free(state->goals);
    state->expenses = NULL;
    state->budgets = NULL;
    state->goals = NULL;
}

int state_find_expense(const State *state, int eid) {
    int i;
    for (i = 0; i < state->expense_count; i++) {
        if (state->expenses[i].eid == eid) {
            return i;
        }
    }
    return -1;
}

Expense *state_find_expense_ptr(State *state, int eid) {
    int index = state_find_expense(state, eid);
    if (index < 0) {
        return NULL;
    }
    return &state->expenses[index];
}

void state_add_expense(State *state, const Expense *expense) {
    grow_expenses(state);
    state->expenses[state->expense_count] = *expense;
    state->expense_count += 1;
}

void state_drop_expense(State *state, int eid) {
    int index = state_find_expense(state, eid);
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < state->expense_count; i++) {
        state->expenses[i] = state->expenses[i + 1];
    }
    state->expense_count -= 1;
}

int state_find_goal(const State *state, int gid) {
    int i;
    for (i = 0; i < state->goal_count; i++) {
        if (state->goals[i].gid == gid) {
            return i;
        }
    }
    return -1;
}

Goal *state_find_goal_ptr(State *state, int gid) {
    int index = state_find_goal(state, gid);
    if (index < 0) {
        return NULL;
    }
    return &state->goals[index];
}

void state_add_goal(State *state, const Goal *goal) {
    grow_goals(state);
    state->goals[state->goal_count] = *goal;
    state->goal_count += 1;
}

void state_drop_goal(State *state, int gid) {
    int index = state_find_goal(state, gid);
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < state->goal_count; i++) {
        state->goals[i] = state->goals[i + 1];
    }
    state->goal_count -= 1;
}

int state_find_budget(const State *state, const char *category) {
    int i;
    for (i = 0; i < state->budget_count; i++) {
        if (strcmp(state->budgets[i].category, category) == 0) {
            return i;
        }
    }
    return -1;
}

void state_set_budget(State *state, const char *category, long long limit) {
    int index = state_find_budget(state, category);
    if (index >= 0) {
        state->budgets[index].limit = limit;
        return;
    }
    grow_budgets(state);
    strncpy(state->budgets[state->budget_count].category, category, MAX_CATEGORY);
    state->budgets[state->budget_count].category[MAX_CATEGORY] = '\0';
    state->budgets[state->budget_count].limit = limit;
    state->budget_count += 1;
}

void state_remove_budget(State *state, const char *category) {
    int index = state_find_budget(state, category);
    if (index < 0) {
        return;
    }
    for (int i = index; i + 1 < state->budget_count; i++) {
        state->budgets[i] = state->budgets[i + 1];
    }
    state->budget_count -= 1;
}

long long state_category_spend(const State *state, const char *category) {
    long long total = 0;
    int i;
    for (i = 0; i < state->expense_count; i++) {
        if (strcmp(state->expenses[i].category, category) == 0) {
            total += state->expenses[i].amount;
        }
    }
    return total;
}

int state_category_count(const State *state, const char *category) {
    int count = 0;
    int i;
    for (i = 0; i < state->expense_count; i++) {
        if (strcmp(state->expenses[i].category, category) == 0) {
            count += 1;
        }
    }
    return count;
}

long long state_total_spend(const State *state) {
    long long total = 0;
    int i;
    for (i = 0; i < state->expense_count; i++) {
        total += state->expenses[i].amount;
    }
    return total;
}

long long state_remaining(const State *state) {
    return state->balance - state_total_spend(state);
}

void out_init(Out *out) {
    out->lines = NULL;
    out->count = 0;
    out->cap = 0;
}

void out_add(Out *out, const char *line) {
    if (out->count == out->cap) {
        int cap = out->cap == 0 ? 8 : out->cap * 2;
        char **grown = realloc(out->lines, sizeof(char *) * (size_t)cap);
        if (grown == NULL) {
            exit(1);
        }
        out->lines = grown;
        out->cap = cap;
    }
    size_t length = strlen(line);
    char *copy = malloc(length + 1);
    if (copy == NULL) {
        exit(1);
    }
    memcpy(copy, line, length + 1);
    out->lines[out->count] = copy;
    out->count += 1;
}

void out_addf(Out *out, const char *format, ...) {
    char buffer[512];
    va_list args;
    va_start(args, format);
    vsnprintf(buffer, sizeof(buffer), format, args);
    va_end(args);
    out_add(out, buffer);
}

void out_clear(Out *out) {
    int i;
    for (i = 0; i < out->count; i++) {
        free(out->lines[i]);
    }
    out->count = 0;
}

void history_init(History *history) {
    history->records = NULL;
    history->count = 0;
    history->cap = 0;
}

void history_push(History *history, const UndoRecord *record) {
    if (history->count == history->cap) {
        int cap = history->cap == 0 ? 16 : history->cap * 2;
        UndoRecord *grown = realloc(history->records, sizeof(UndoRecord) * (size_t)cap);
        if (grown == NULL) {
            exit(1);
        }
        history->records = grown;
        history->cap = cap;
    }
    history->records[history->count] = *record;
    history->count += 1;
}

int history_pop(History *history, UndoRecord *out) {
    if (history->count == 0) {
        return 0;
    }
    history->count -= 1;
    *out = history->records[history->count];
    return 1;
}

void history_free(History *history) {
    free(history->records);
    history->records = NULL;
    history->count = 0;
    history->cap = 0;
}
