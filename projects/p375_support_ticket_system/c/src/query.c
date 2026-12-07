#include "app.h"

void select_items(const Store *store, const char *state, const char *agent,
                  int has_agent, Ticket *picked, int *count) {
    int index = 0;
    int used = 0;
    while (index < store->count) {
        const Ticket *item = &store->items[index];
        if (strcmp(state, "ALL") != 0 && strcmp(item->state, state) != 0) {
            index += 1;
            continue;
        }
        if (has_agent && strcmp(item->agent, agent) != 0) {
            index += 1;
            continue;
        }
        picked[used] = *item;
        used += 1;
        index += 1;
    }
    *count = used;
}

void format_detail(const Ticket *item, char *line) {
    snprintf(line, MAX_LINE_LEN, "T %s %d %s %s %d %d %d %s",
             item->tid, item->priority, item->state, item->agent,
             item->minutes, item->escalated, score(item), item->subject);
}

void run_query(Store *store, char **args, int argc, Outcome *out) {
    Ticket picked[MAX_TICKETS];
    char line[MAX_LINE_LEN];
    int count = 0;
    int index = 0;
    const char *agent = "";
    int has_agent = 0;
    if (argc < 1 || argc > 2) {
        outcome_fail(out, "ERR SYNTAX");
        return;
    }
    if (strcmp(args[0], "ALL") != 0 && !valid_state(args[0])) {
        outcome_fail(out, "ERR STATE");
        return;
    }
    if (argc == 2) {
        has_agent = 1;
        agent = args[1];
    }
    select_items(store, args[0], agent, has_agent, picked, &count);
    sort_items(picked, count);
    outcome_init(out, 1);
    snprintf(line, sizeof line, "OK QUERY %d", count);
    outcome_add(out, line);
    while (index < count) {
        format_detail(&picked[index], line);
        outcome_add(out, line);
        index += 1;
    }
}
