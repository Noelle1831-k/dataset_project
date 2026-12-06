#include "app.h"

static void do_optimize(State *state, char **toks, char *out, size_t cap) {
    long long target = 0;
    long long total = 0;
    Entry **expenses = NULL;
    int n = 0;
    int i = 0;
    int wrote = 0;
    size_t used = 0;
    CutPlan plan;
    if (!to_cents(toks[1], &target)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (target <= 0) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    expenses = (Entry **)malloc((size_t)(state->entry_count + 1) * sizeof(Entry *));
    if (expenses == NULL) {
        snprintf(out, cap, "ERR DOMAIN");
        return;
    }
    n = collect_expenses(state, expenses, state->entry_count);
    plan = greedy_cut(expenses, n, target);
    total = expense_total(state);
    if (!plan.possible) {
        snprintf(out, cap, "OPT IMPOSSIBLE %lld", plan.max_cut);
        free(plan.chosen);
        free(expenses);
        return;
    }
    used = (size_t)snprintf(out, cap, "OPT %d %lld %lld", plan.chosen_count,
                            plan.acc, total - plan.acc);
    for (i = 0; i < plan.chosen_count; i += 1) {
        if (used >= cap) {
            break;
        }
        wrote = snprintf(out + used, cap - used, "\n%s %s %lld",
                         plan.chosen[i]->id, plan.chosen[i]->cat,
                         plan.chosen[i]->cents);
        if (wrote < 0) {
            break;
        }
        used += (size_t)wrote;
    }
    free(plan.chosen);
    free(expenses);
}

static void dispatch(State *state, char **toks, int count, char *out, size_t cap) {
    const char *cmd = toks[0];
    if (!is_command(cmd)) {
        snprintf(out, cap, "ERR SYNTAX");
        return;
    }
    if (arity_bad(cmd, count)) {
        snprintf(out, cap, "ERR ARGS");
        return;
    }
    if (strcmp(cmd, "INCOME") == 0) {
        do_income(state, toks, out, cap);
    } else if (strcmp(cmd, "EXPENSE") == 0) {
        do_expense(state, toks, out, cap);
    } else if (strcmp(cmd, "DEL") == 0) {
        do_del(state, toks, out, cap);
    } else if (strcmp(cmd, "SETGOAL") == 0) {
        do_setgoal(state, toks, out, cap);
    } else if (strcmp(cmd, "LIST") == 0) {
        do_list(state, toks, count, out, cap);
    } else if (strcmp(cmd, "REPORT") == 0) {
        report(state, out, cap);
    } else if (strcmp(cmd, "OPTIMIZE") == 0) {
        do_optimize(state, toks, out, cap);
    } else if (strcmp(cmd, "SUGGEST") == 0) {
        suggest(state, toks, out, cap);
    } else if (strcmp(cmd, "UNDO") == 0) {
        undo(state, out, cap);
    } else {
        stats(state, out, cap);
    }
}

void run_command(State *state, char *line, char *out, size_t cap) {
    char *toks[16];
    int count = split_line(line, toks, 16);
    if (count == 0) {
        out[0] = '\0';
        return;
    }
    dispatch(state, toks, count, out, cap);
}

int main(void) {
    State state;
    char line[4096];
    static char out[262144];
    state_init(&state);
    while (fgets(line, sizeof(line), stdin) != NULL) {
        char *scan = line;
        while (*scan == ' ' || *scan == '\t') {
            scan += 1;
        }
        if (strncmp(scan, "QUIT", 4) == 0) {
            char next = scan[4];
            if (next == '\0' || next == '\n' || next == '\r' ||
                next == ' ' || next == '\t') {
                break;
            }
        }
        out[0] = '\0';
        run_command(&state, line, out, sizeof(out));
        if (out[0] != '\0') {
            printf("%s\n", out);
        }
    }
    state_free(&state);
    return 0;
}
