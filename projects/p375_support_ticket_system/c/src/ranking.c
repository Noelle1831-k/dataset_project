#include "app.h"

int score(const Ticket *item) {
    int bonus = 0;
    if (strcmp(item->state, "OPEN") == 0) {
        bonus = 400;
    } else if (strcmp(item->state, "PENDING") == 0) {
        bonus = 250;
    } else if (strcmp(item->state, "RESOLVED") == 0) {
        bonus = 100;
    }
    return item->priority * 1000 + item->minutes / 20 + item->escalated * 250 + bonus;
}

int rank_less(const Ticket *left, const Ticket *right) {
    int a = score(left);
    int b = score(right);
    if (a != b) {
        return a > b;
    }
    return strcmp(left->tid, right->tid) < 0;
}

void sort_items(Ticket *items, int count) {
    int i = 1;
    while (i < count) {
        Ticket key = items[i];
        int j = i - 1;
        while (j >= 0 && rank_less(&key, &items[j])) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
        i += 1;
    }
}

void run_top(Store *store, char **args, int argc, Outcome *out) {
    Ticket ordered[MAX_TICKETS];
    char line[MAX_LINE_LEN];
    int k = 0;
    int limit = 0;
    int index = 0;
    int count = 0;
    if (argc != 1) {
        outcome_fail(out, "ERR SYNTAX");
        return;
    }
    if (!parse_k(args[0], &k)) {
        outcome_fail(out, "ERR K");
        return;
    }
    count = store_snapshot(store, ordered);
    sort_items(ordered, count);
    limit = k;
    if (limit > count) {
        limit = count;
    }
    outcome_init(out, 1);
    snprintf(line, sizeof line, "OK TOP %d", limit);
    outcome_add(out, line);
    while (index < limit) {
        snprintf(line, sizeof line, "R %d %s %d", index + 1, ordered[index].tid, score(&ordered[index]));
        outcome_add(out, line);
        index += 1;
    }
}
