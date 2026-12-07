#include "common.h"

static bool grow_accounts(Registry *reg)
{
    int next = reg->account_cap == 0 ? 8 : reg->account_cap * 2;
    Account *fresh = realloc(reg->accounts, (size_t)next * sizeof(Account));
    if (fresh == NULL) {
        return false;
    }
    reg->accounts = fresh;
    reg->account_cap = next;
    return true;
}

static bool grow_budgets(Registry *reg)
{
    int next = reg->budget_cap == 0 ? 8 : reg->budget_cap * 2;
    Budget *fresh = realloc(reg->budgets, (size_t)next * sizeof(Budget));
    if (fresh == NULL) {
        return false;
    }
    reg->budgets = fresh;
    reg->budget_cap = next;
    return true;
}

static bool grow_entries(Registry *reg)
{
    int next = reg->entry_cap == 0 ? 16 : reg->entry_cap * 2;
    Entry *fresh = realloc(reg->entries, (size_t)next * sizeof(Entry));
    if (fresh == NULL) {
        return false;
    }
    reg->entries = fresh;
    reg->entry_cap = next;
    return true;
}

static bool grow_goals(Registry *reg)
{
    int next = reg->goal_cap == 0 ? 8 : reg->goal_cap * 2;
    Goal *fresh = realloc(reg->goals, (size_t)next * sizeof(Goal));
    if (fresh == NULL) {
        return false;
    }
    reg->goals = fresh;
    reg->goal_cap = next;
    return true;
}

StatusCode reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
    return ST_OK;
}

void reg_free(Registry *reg)
{
    free(reg->accounts);
    free(reg->budgets);
    free(reg->entries);
    free(reg->goals);
    memset(reg, 0, sizeof(*reg));
}

Account *reg_find_account(Registry *reg, const char *key)
{
    for (int index = 0; index < reg->account_count; index++) {
        if (strcmp(reg->accounts[index].id, key) == 0) {
            return &reg->accounts[index];
        }
    }
    return NULL;
}

Budget *reg_find_budget(Registry *reg, const char *key)
{
    for (int index = 0; index < reg->budget_count; index++) {
        if (strcmp(reg->budgets[index].cat, key) == 0) {
            return &reg->budgets[index];
        }
    }
    return NULL;
}

Entry *reg_find_entry(Registry *reg, const char *key)
{
    for (int index = 0; index < reg->entry_count; index++) {
        if (strcmp(reg->entries[index].id, key) == 0) {
            return &reg->entries[index];
        }
    }
    return NULL;
}

Goal *reg_find_goal(Registry *reg, const char *key)
{
    for (int index = 0; index < reg->goal_count; index++) {
        if (strcmp(reg->goals[index].id, key) == 0) {
            return &reg->goals[index];
        }
    }
    return NULL;
}

StatusCode reg_add_account(Registry *reg, const Account *account)
{
    if (reg_find_account(reg, account->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->account_count == reg->account_cap && !grow_accounts(reg)) {
        return ST_BAD_ARG;
    }
    reg->accounts[reg->account_count++] = *account;
    return ST_OK;
}

StatusCode reg_put_budget(Registry *reg, const Budget *budget)
{
    Budget *found = reg_find_budget(reg, budget->cat);
    if (found != NULL) {
        *found = *budget;
        return ST_OK;
    }
    if (reg->budget_count == reg->budget_cap && !grow_budgets(reg)) {
        return ST_BAD_ARG;
    }
    reg->budgets[reg->budget_count++] = *budget;
    return ST_OK;
}

StatusCode reg_add_entry(Registry *reg, const Entry *entry)
{
    if (reg_find_entry(reg, entry->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->entry_count == reg->entry_cap && !grow_entries(reg)) {
        return ST_BAD_ARG;
    }
    reg->entries[reg->entry_count++] = *entry;
    return ST_OK;
}

StatusCode reg_add_goal(Registry *reg, const Goal *goal)
{
    if (reg_find_goal(reg, goal->id) != NULL) {
        return ST_DUPLICATE;
    }
    if (reg->goal_count == reg->goal_cap && !grow_goals(reg)) {
        return ST_BAD_ARG;
    }
    reg->goals[reg->goal_count++] = *goal;
    return ST_OK;
}

void reg_capture(Registry *reg, int table, const char *key, JournalRecord *out)
{
    memset(out, 0, sizeof(*out));
    out->table = table;
    strncpy(out->key, key, DOM_NAME_MAX);
    if (table == TBL_ACCOUNTS) {
        Account *found = reg_find_account(reg, key);
        if (found != NULL) {
            out->has_snapshot = 1;
            out->snap.account = *found;
        }
    } else if (table == TBL_BUDGETS) {
        Budget *found = reg_find_budget(reg, key);
        if (found != NULL) {
            out->has_snapshot = 1;
            out->snap.budget = *found;
        }
    } else if (table == TBL_ENTRIES) {
        Entry *found = reg_find_entry(reg, key);
        if (found != NULL) {
            out->has_snapshot = 1;
            out->snap.entry = *found;
        }
    } else if (table == TBL_GOALS) {
        Goal *found = reg_find_goal(reg, key);
        if (found != NULL) {
            out->has_snapshot = 1;
            out->snap.goal = *found;
        }
    }
}

StatusCode reg_remove_any(Registry *reg, int table, const char *key)
{
    if (table == TBL_ACCOUNTS) {
        for (int index = 0; index < reg->account_count; index++) {
            if (strcmp(reg->accounts[index].id, key) == 0) {
                memmove(&reg->accounts[index], &reg->accounts[index + 1],
                        (size_t)(reg->account_count - index - 1) * sizeof(Account));
                reg->account_count--;
                return ST_OK;
            }
        }
    } else if (table == TBL_BUDGETS) {
        for (int index = 0; index < reg->budget_count; index++) {
            if (strcmp(reg->budgets[index].cat, key) == 0) {
                memmove(&reg->budgets[index], &reg->budgets[index + 1],
                        (size_t)(reg->budget_count - index - 1) * sizeof(Budget));
                reg->budget_count--;
                return ST_OK;
            }
        }
    } else if (table == TBL_ENTRIES) {
        for (int index = 0; index < reg->entry_count; index++) {
            if (strcmp(reg->entries[index].id, key) == 0) {
                memmove(&reg->entries[index], &reg->entries[index + 1],
                        (size_t)(reg->entry_count - index - 1) * sizeof(Entry));
                reg->entry_count--;
                return ST_OK;
            }
        }
    } else if (table == TBL_GOALS) {
        for (int index = 0; index < reg->goal_count; index++) {
            if (strcmp(reg->goals[index].id, key) == 0) {
                memmove(&reg->goals[index], &reg->goals[index + 1],
                        (size_t)(reg->goal_count - index - 1) * sizeof(Goal));
                reg->goal_count--;
                return ST_OK;
            }
        }
    }
    return ST_NOT_FOUND;
}

StatusCode reg_restore(Registry *reg, const JournalRecord *snapshot)
{
    if (!snapshot->has_snapshot) {
        reg_remove_any(reg, snapshot->table, snapshot->key);
        return ST_OK;
    }
    if (snapshot->table == TBL_ACCOUNTS) {
        Account *found = reg_find_account(reg, snapshot->key);
        if (found != NULL) {
            *found = snapshot->snap.account;
            return ST_OK;
        }
        return reg_add_account(reg, &snapshot->snap.account);
    }
    if (snapshot->table == TBL_BUDGETS) {
        return reg_put_budget(reg, &snapshot->snap.budget);
    }
    if (snapshot->table == TBL_ENTRIES) {
        Entry *found = reg_find_entry(reg, snapshot->key);
        if (found != NULL) {
            *found = snapshot->snap.entry;
            return ST_OK;
        }
        return reg_add_entry(reg, &snapshot->snap.entry);
    }
    Goal *found = reg_find_goal(reg, snapshot->key);
    if (found != NULL) {
        *found = snapshot->snap.goal;
        return ST_OK;
    }
    return reg_add_goal(reg, &snapshot->snap.goal);
}

long long reg_category_spend(Registry *reg, const char *cat)
{
    long long total = 0;
    for (int index = 0; index < reg->entry_count; index++) {
        Entry *entry = &reg->entries[index];
        if (entry->kind == DOM_EXPENSE && strcmp(entry->cat, cat) == 0) {
            total += entry->amt;
        }
    }
    return total;
}
