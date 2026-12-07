#include "common.h"

static int name_cmp(const void *a, const void *b) {
    return strcmp((const char *)a, (const char *)b);
}

static int budget_index(const Registry *reg, const char *category) {
    int i;
    for (i = 0; i < reg->budgets.n; i += 1) {
        if (strcmp(reg->budgets.names[i], category) == 0) {
            return i;
        }
    }
    return -1;
}

void reg_init(Registry *reg) {
    reg->n_records = 0;
    reg->budgets.n = 0;
    reg->total_cents = 0;
}

int reg_find(const Registry *reg, int64_t rid) {
    int i;
    for (i = 0; i < reg->n_records; i += 1) {
        if (reg->records[i].rid == rid) {
            return i;
        }
    }
    return -1;
}

bool reg_has(const Registry *reg, int64_t rid) {
    return reg_find(reg, rid) >= 0;
}

StatusCode reg_insert(Registry *reg, const Expense *rec, const char **err) {
    if (reg_find(reg, rec->rid) >= 0 || reg->n_records >= MAX_RECORDS) {
        *err = "FULL";
        return ST_BAD_ARG;
    }
    reg->records[reg->n_records] = *rec;
    reg->n_records += 1;
    reg->total_cents += rec->cents;
    return ST_OK;
}

StatusCode reg_replace(Registry *reg, int64_t rid, const Expense *rec, const char **err) {
    int at = reg_find(reg, rid);
    if (at < 0) {
        *err = "NOT_FOUND";
        return ST_NOT_FOUND;
    }
    reg->total_cents += rec->cents - reg->records[at].cents;
    reg->records[at] = *rec;
    return ST_OK;
}

bool reg_remove(Registry *reg, int64_t rid) {
    int at = reg_find(reg, rid);
    int i;
    if (at < 0) {
        return false;
    }
    reg->total_cents -= reg->records[at].cents;
    for (i = at; i + 1 < reg->n_records; i += 1) {
        reg->records[i] = reg->records[i + 1];
    }
    reg->n_records -= 1;
    return true;
}

StatusCode reg_set_budget(Registry *reg, const char *category, int64_t cents, const char **err) {
    int at = budget_index(reg, category);
    if (at < 0) {
        if (reg->budgets.n >= MAX_CATS) {
            *err = "FULL";
            return ST_BAD_ARG;
        }
        at = reg->budgets.n;
        snprintf(reg->budgets.names[at], CAT_MAX, "%s", category);
        reg->budgets.n += 1;
    }
    reg->budgets.cents[at] = cents;
    return ST_OK;
}

int64_t reg_budget_of(const Registry *reg, const char *category) {
    int at = budget_index(reg, category);
    if (at < 0) {
        return 0;
    }
    return reg->budgets.cents[at];
}

int reg_categories(const Registry *reg, char names[][CAT_MAX], int max) {
    int n = 0;
    int i;
    for (i = 0; i < reg->budgets.n && n < max; i += 1) {
        snprintf(names[n], CAT_MAX, "%s", reg->budgets.names[i]);
        n += 1;
    }
    for (i = 0; i < reg->n_records && n < max; i += 1) {
        int j;
        bool seen = false;
        for (j = 0; j < n; j += 1) {
            if (strcmp(names[j], reg->records[i].category) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            snprintf(names[n], CAT_MAX, "%s", reg->records[i].category);
            n += 1;
        }
    }
    qsort(names, (size_t)n, sizeof(names[0]), name_cmp);
    return n;
}

int64_t reg_spend_for(const Registry *reg, const char *category) {
    int64_t total = 0;
    int i;
    for (i = 0; i < reg->n_records; i += 1) {
        if (strcmp(reg->records[i].category, category) == 0) {
            total += reg->records[i].cents;
        }
    }
    return total;
}

void reg_snapshot(const Registry *reg, Snapshot *snap) {
    snap->n_records = reg->n_records;
    memcpy(snap->records, reg->records, sizeof(Expense) * (size_t)reg->n_records);
    snap->budgets = reg->budgets;
}

void reg_restore(Registry *reg, const Snapshot *snap) {
    int i;
    reg->n_records = snap->n_records;
    memcpy(reg->records, snap->records, sizeof(Expense) * (size_t)snap->n_records);
    reg->budgets = snap->budgets;
    reg->total_cents = 0;
    for (i = 0; i < reg->n_records; i += 1) {
        reg->total_cents += reg->records[i].cents;
    }
}
