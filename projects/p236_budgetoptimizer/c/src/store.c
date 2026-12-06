#include "app.h"

void state_init(State *state) {
    state->entries = NULL;
    state->entry_count = 0;
    state->entry_cap = 0;
    state->goals = NULL;
    state->goal_count = 0;
    state->goal_cap = 0;
    state->ledger = NULL;
    state->ledger_count = 0;
    state->ledger_cap = 0;
}

void state_free(State *state) {
    free(state->entries);
    free(state->goals);
    free(state->ledger);
    state->entries = NULL;
    state->goals = NULL;
    state->ledger = NULL;
    state->entry_count = 0;
    state->goal_count = 0;
    state->ledger_count = 0;
}

static int ensure_entry_cap(State *state, int need) {
    Entry *next = NULL;
    int cap = state->entry_cap == 0 ? 8 : state->entry_cap;
    if (need <= state->entry_cap) {
        return 1;
    }
    while (cap < need) {
        cap = cap * 2;
    }
    next = (Entry *)realloc(state->entries, (size_t)cap * sizeof(Entry));
    if (next == NULL) {
        return 0;
    }
    state->entries = next;
    state->entry_cap = cap;
    return 1;
}

Entry *find_entry(State *state, const char *ident) {
    int i = 0;
    for (i = 0; i < state->entry_count; i += 1) {
        if (strcmp(state->entries[i].id, ident) == 0) {
            return &state->entries[i];
        }
    }
    return NULL;
}

int add_entry(State *state, const Entry *entry) {
    Entry *slot = NULL;
    if (!ensure_entry_cap(state, state->entry_count + 1)) {
        return 0;
    }
    slot = &state->entries[state->entry_count];
    snprintf(slot->id, sizeof(slot->id), "%.12s", entry->id);
    snprintf(slot->kind, sizeof(slot->kind), "%.3s", entry->kind);
    snprintf(slot->cat, sizeof(slot->cat), "%.16s", entry->cat);
    slot->cents = entry->cents;
    state->entry_count += 1;
    return 1;
}

int remove_entry(State *state, const char *ident, Entry *removed) {
    int i = 0;
    int j = 0;
    for (i = 0; i < state->entry_count; i += 1) {
        if (strcmp(state->entries[i].id, ident) == 0) {
            if (removed != NULL) {
                *removed = state->entries[i];
            }
            for (j = i + 1; j < state->entry_count; j += 1) {
                state->entries[j - 1] = state->entries[j];
            }
            state->entry_count -= 1;
            return 1;
        }
    }
    return 0;
}

int collect_entries(State *state, Entry **out, int cap) {
    int count = 0;
    int i = 0;
    for (i = 0; i < state->entry_count && count < cap; i += 1) {
        out[count] = &state->entries[i];
        count += 1;
    }
    return count;
}

int collect_expenses(State *state, Entry **out, int cap) {
    int count = 0;
    int i = 0;
    for (i = 0; i < state->entry_count && count < cap; i += 1) {
        if (strcmp(state->entries[i].kind, "OUT") == 0) {
            out[count] = &state->entries[i];
            count += 1;
        }
    }
    return count;
}

int collect_incomes(State *state, Entry **out, int cap) {
    int count = 0;
    int i = 0;
    for (i = 0; i < state->entry_count && count < cap; i += 1) {
        if (strcmp(state->entries[i].kind, "IN") == 0) {
            out[count] = &state->entries[i];
            count += 1;
        }
    }
    return count;
}

long long expense_total(State *state) {
    long long total = 0;
    int i = 0;
    for (i = 0; i < state->entry_count; i += 1) {
        if (strcmp(state->entries[i].kind, "OUT") == 0) {
            total += state->entries[i].cents;
        }
    }
    return total;
}

long long income_total(State *state) {
    long long total = 0;
    int i = 0;
    for (i = 0; i < state->entry_count; i += 1) {
        if (strcmp(state->entries[i].kind, "IN") == 0) {
            total += state->entries[i].cents;
        }
    }
    return total;
}

long long *goal_find(State *state, const char *cat) {
    int i = 0;
    for (i = 0; i < state->goal_count; i += 1) {
        if (strcmp(state->goals[i].cat, cat) == 0) {
            return &state->goals[i].cents;
        }
    }
    return NULL;
}

void goal_set(State *state, const char *cat, long long cents) {
    long long *slot = goal_find(state, cat);
    if (slot != NULL) {
        *slot = cents;
        return;
    }
    if (state->goal_count >= state->goal_cap) {
        int cap = state->goal_cap == 0 ? 8 : state->goal_cap * 2;
        Goal *next = (Goal *)realloc(state->goals, (size_t)cap * sizeof(Goal));
        if (next == NULL) {
            return;
        }
        state->goals = next;
        state->goal_cap = cap;
    }
    snprintf(state->goals[state->goal_count].cat,
             sizeof(state->goals[state->goal_count].cat), "%.16s", cat);
    state->goals[state->goal_count].cents = cents;
    state->goal_count += 1;
}

int goal_remove(State *state, const char *cat) {
    int i = 0;
    int j = 0;
    for (i = 0; i < state->goal_count; i += 1) {
        if (strcmp(state->goals[i].cat, cat) == 0) {
            for (j = i + 1; j < state->goal_count; j += 1) {
                state->goals[j - 1] = state->goals[j];
            }
            state->goal_count -= 1;
            return 1;
        }
    }
    return 0;
}

int ledger_push(State *state, const LedgerAction *action) {
    if (state->ledger_count >= state->ledger_cap) {
        int cap = state->ledger_cap == 0 ? 16 : state->ledger_cap * 2;
        LedgerAction *next = (LedgerAction *)realloc(
            state->ledger, (size_t)cap * sizeof(LedgerAction));
        if (next == NULL) {
            return 0;
        }
        state->ledger = next;
        state->ledger_cap = cap;
    }
    state->ledger[state->ledger_count] = *action;
    state->ledger_count += 1;
    return 1;
}
