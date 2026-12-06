#include "app.h"

static void add_warning(State *state, const char *category, Out *out) {
    int index = state_find_budget(state, category);
    if (index < 0) {
        return;
    }
    long long spend = state_category_spend(state, category);
    if (spend > state->budgets[index].limit) {
        out_addf(out, "WARN OVER %s %lld %lld", category, spend, state->budgets[index].limit);
    }
}

void cmd_setup(State *state, char **args, int argc, Out *out) {
    long long balance = 0;
    if (argc != 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (state->initialized) {
        out_add(out, "ERR ALREADY");
        return;
    }
    if (!is_digits(args[0])) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_bounded(args[0], MAX_BALANCE, &balance)) {
        out_add(out, "ERR RANGE");
        return;
    }
    state->initialized = 1;
    state->balance = balance;
    out_addf(out, "OK SETUP %lld", balance);
}

void cmd_add(State *state, History *history, char **args, int argc, Out *out) {
    int eid = 0;
    long long amount = 0;
    int day = 0;
    if (argc != 4) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!state->initialized) {
        out_add(out, "ERR NOINIT");
        return;
    }
    if (!is_digits(args[0]) || !valid_category(args[1]) || !is_digits(args[2]) || !is_digits(args[3])) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_id(args[0], &eid) || !parse_money(args[2], &amount)
        || amount == 0 || !parse_day(args[3], &day)) {
        out_add(out, "ERR RANGE");
        return;
    }
    if (state_find_expense(state, eid) >= 0) {
        out_add(out, "ERR DUP");
        return;
    }
    Expense expense;
    UndoRecord record;
    memset(&expense, 0, sizeof(expense));
    memset(&record, 0, sizeof(record));
    expense.eid = eid;
    strncpy(expense.category, args[1], MAX_CATEGORY);
    expense.category[MAX_CATEGORY] = '\0';
    expense.amount = amount;
    expense.day = day;
    state_add_expense(state, &expense);
    record.kind = UNDO_ADD;
    record.id = eid;
    history_push(history, &record);
    out_addf(out, "OK ADD %d %lld", eid, state_category_spend(state, expense.category));
    add_warning(state, expense.category, out);
}

void cmd_upd(State *state, History *history, char **args, int argc, Out *out) {
    int eid = 0;
    long long amount = 0;
    int day = 0;
    if (argc != 3) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!state->initialized) {
        out_add(out, "ERR NOINIT");
        return;
    }
    if (!is_digits(args[0]) || !is_digits(args[1]) || !is_digits(args[2])) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_id(args[0], &eid) || !parse_money(args[1], &amount)
        || amount == 0 || !parse_day(args[2], &day)) {
        out_add(out, "ERR RANGE");
        return;
    }
    Expense *expense = state_find_expense_ptr(state, eid);
    if (expense == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = UNDO_UPD;
    record.id = eid;
    record.amount = expense->amount;
    record.day = expense->day;
    history_push(history, &record);
    expense->amount = amount;
    expense->day = day;
    out_addf(out, "OK UPD %d %lld", eid, state_category_spend(state, expense->category));
    add_warning(state, expense->category, out);
}

void cmd_del(State *state, History *history, char **args, int argc, Out *out) {
    int eid = 0;
    if (argc != 1) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!state->initialized) {
        out_add(out, "ERR NOINIT");
        return;
    }
    if (!is_digits(args[0])) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_id(args[0], &eid)) {
        out_add(out, "ERR RANGE");
        return;
    }
    Expense *expense = state_find_expense_ptr(state, eid);
    if (expense == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    UndoRecord record;
    memset(&record, 0, sizeof(record));
    record.kind = UNDO_DEL;
    record.id = eid;
    record.expense = *expense;
    history_push(history, &record);
    state_drop_expense(state, eid);
    out_addf(out, "OK DEL %d", eid);
}

void cmd_budget(State *state, History *history, char **args, int argc, Out *out) {
    long long limit = 0;
    int index;
    UndoRecord record;
    if (argc != 2) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!state->initialized) {
        out_add(out, "ERR NOINIT");
        return;
    }
    if (!valid_category(args[0]) || !is_digits(args[1])) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_bounded(args[1], MAX_MONEY, &limit)) {
        out_add(out, "ERR RANGE");
        return;
    }
    memset(&record, 0, sizeof(record));
    record.kind = UNDO_BUDGET;
    strncpy(record.category, args[0], MAX_CATEGORY);
    record.category[MAX_CATEGORY] = '\0';
    index = state_find_budget(state, args[0]);
    record.has_prev = index >= 0;
    if (record.has_prev) {
        record.prev = state->budgets[index].limit;
    }
    history_push(history, &record);
    if (limit == 0) {
        state_remove_budget(state, args[0]);
    } else {
        state_set_budget(state, args[0], limit);
    }
    out_addf(out, "OK BUDGET %s %lld", args[0], limit);
}

void cmd_goal(State *state, History *history, char **args, int argc, Out *out) {
    int gid = 0;
    long long target = 0;
    long long monthly = 0;
    long long months;
    Goal goal;
    UndoRecord record;
    if (argc != 3) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!state->initialized) {
        out_add(out, "ERR NOINIT");
        return;
    }
    for (int i = 0; i < argc; i++) {
        if (!is_digits(args[i])) {
            out_add(out, "ERR ARG");
            return;
        }
    }
    if (!parse_id(args[0], &gid) || !parse_money(args[1], &target)
        || !parse_money(args[2], &monthly)) {
        out_add(out, "ERR RANGE");
        return;
    }
    if (target == 0 || monthly == 0) {
        out_add(out, "ERR RANGE");
        return;
    }
    if (state_find_goal(state, gid) >= 0) {
        out_add(out, "ERR DUP");
        return;
    }
    memset(&goal, 0, sizeof(goal));
    memset(&record, 0, sizeof(record));
    goal.gid = gid;
    goal.target = target;
    goal.monthly = monthly;
    goal.saved = 0;
    state_add_goal(state, &goal);
    record.kind = UNDO_GOAL;
    record.id = gid;
    history_push(history, &record);
    months = (target + monthly - 1) / monthly;
    out_addf(out, "OK GOAL %d %lld", gid, months);
}

void cmd_save(State *state, History *history, char **args, int argc, Out *out) {
    int gid = 0;
    long long amount = 0;
    long long pct;
    Goal *goal;
    UndoRecord record;
    if (argc != 2) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!state->initialized) {
        out_add(out, "ERR NOINIT");
        return;
    }
    if (!is_digits(args[0]) || !is_digits(args[1])) {
        out_add(out, "ERR ARG");
        return;
    }
    if (!parse_id(args[0], &gid) || !parse_money(args[1], &amount) || amount == 0) {
        out_add(out, "ERR RANGE");
        return;
    }
    goal = state_find_goal_ptr(state, gid);
    if (goal == NULL) {
        out_add(out, "ERR NOENT");
        return;
    }
    if (goal->saved + amount > MAX_MONEY) {
        out_add(out, "ERR RANGE");
        return;
    }
    goal->saved += amount;
    memset(&record, 0, sizeof(record));
    record.kind = UNDO_SAVE;
    record.id = gid;
    record.amount = amount;
    history_push(history, &record);
    pct = goal->saved * 10000 / goal->target;
    if (pct > 10000) {
        pct = 10000;
    }
    out_addf(out, "OK SAVE %d %lld %lld %s", gid, goal->saved, pct,
             goal->saved >= goal->target ? "DONE" : "SAVING");
}

void cmd_undo(State *state, History *history, char **args, int argc, Out *out) {
    UndoRecord record;
    (void)args;
    if (argc != 0) {
        out_add(out, "ERR ARGS");
        return;
    }
    if (!history_pop(history, &record)) {
        out_add(out, "ERR EMPTY");
        return;
    }
    apply_undo(state, &record);
    if (record.kind == UNDO_BUDGET) {
        out_add(out, "OK UNDO BUDGET 0");
    } else {
        out_addf(out, "OK UNDO %s %d", undo_kind_name(record.kind), record.id);
    }
}
