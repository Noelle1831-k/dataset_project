#include "app.h"

int find_sale(const Ledger *ledger, const char *sid) {
    for (int i = 0; i < ledger->sale_count; ++i) {
        if (strcmp(ledger->sales[i].id, sid) == 0) {
            return i;
        }
    }
    return -1;
}

int insert_sale(Ledger *ledger, const Sale *rec) {
    if (ledger->sale_count >= MAX_SALES) {
        return 0;
    }
    if (find_sale(ledger, rec->id) >= 0) {
        return 0;
    }
    ledger->sales[ledger->sale_count] = *rec;
    ledger->sale_count += 1;
    return 1;
}

int erase_sale(Ledger *ledger, const char *sid, Sale *out) {
    int pos = find_sale(ledger, sid);
    if (pos < 0) {
        return 0;
    }
    *out = ledger->sales[pos];
    for (int i = pos; i + 1 < ledger->sale_count; ++i) {
        ledger->sales[i] = ledger->sales[i + 1];
    }
    ledger->sale_count -= 1;
    return 1;
}

int get_goal(const Ledger *ledger, const char *rep, long long *target) {
    for (int i = 0; i < ledger->goal_count; ++i) {
        if (strcmp(ledger->goals[i].rep, rep) == 0) {
            *target = ledger->goals[i].target;
            return 1;
        }
    }
    return 0;
}

bool has_goal(const Ledger *ledger, const char *rep) {
    long long target = 0;
    return get_goal(ledger, rep, &target) != 0;
}

void set_goal(Ledger *ledger, const char *rep, long long target) {
    for (int i = 0; i < ledger->goal_count; ++i) {
        if (strcmp(ledger->goals[i].rep, rep) == 0) {
            ledger->goals[i].target = target;
            return;
        }
    }
    if (ledger->goal_count < MAX_GOALS) {
        Goal *goal = &ledger->goals[ledger->goal_count];
        snprintf(goal->rep, IDENT_MAX + 1, "%s", rep);
        goal->target = target;
        ledger->goal_count += 1;
    }
}

void drop_goal(Ledger *ledger, const char *rep) {
    for (int i = 0; i < ledger->goal_count; ++i) {
        if (strcmp(ledger->goals[i].rep, rep) == 0) {
            for (int j = i; j + 1 < ledger->goal_count; ++j) {
                ledger->goals[j] = ledger->goals[j + 1];
            }
            ledger->goal_count -= 1;
            return;
        }
    }
}

int next_seq(Ledger *ledger) {
    ledger->seq += 1;
    return ledger->seq;
}
