#ifndef BUDGET_TYPES_H
#define BUDGET_TYPES_H

#include <stddef.h>

#define MAX_CAT 16
#define MAX_ID 12
#define MAX_CENTS 1000000000000000LL

/* One ledger row: income rows use category "-" and kind "IN". */
typedef struct Entry {
    char id[MAX_ID + 1];
    char kind[8];
    char cat[MAX_CAT + 1];
    long long cents;
} Entry;

typedef struct LedgerAction {
    int op;
    Entry snap;
} LedgerAction;

typedef struct Engine {
    Entry *entries;
    size_t count;
    size_t capacity;
    char **goal_cats;
    long long *goal_vals;
    size_t goal_count;
    size_t goal_cap;
    LedgerAction *ledger;
    size_t ledger_len;
    size_t ledger_cap;
    int calls;
} Engine;

#endif
