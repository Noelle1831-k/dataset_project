#include "common.h"

static int find_category(const Registry *reg, const char *name)
{
    for (int i = 0; i < reg->category_count; i += 1) {
        if (strcmp(reg->categories[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void reg_init(Registry *reg)
{
    memset(reg, 0, sizeof(*reg));
    reg->next_seq = 1;
}

int reg_find_goal(const Registry *reg, const char *goal_id)
{
    for (int i = 0; i < reg->goal_count; i += 1) {
        if (strcmp(reg->goals[i].id, goal_id) == 0) {
            return i;
        }
    }
    return -1;
}

bool reg_has_txn(const Registry *reg, const char *txn_id)
{
    for (int i = 0; i < reg->txn_count; i += 1) {
        if (strcmp(reg->txn_ids[i], txn_id) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode reg_check_goal_slot(const Registry *reg)
{
    if (reg->goal_count >= MAX_GOALS) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode reg_check_txn_slot(const Registry *reg)
{
    if (reg->txn_count >= MAX_TXNS) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode reg_check_category_slot(const Registry *reg, const char *category)
{
    if (find_category(reg, category) < 0 && reg->category_count >= MAX_CATEGORIES) {
        return ST_RANGE;
    }
    return ST_OK;
}

StatusCode reg_add_goal(Registry *reg, const char *goal_id, int64_t target,
                        int64_t due, int *index_out)
{
    DomGoal goal;
    StatusCode status = dom_build_goal(goal_id, target, due, reg->next_seq, &goal);
    if (status != ST_OK) {
        return status;
    }
    reg->goals[reg->goal_count] = goal;
    strcpy(reg->order[reg->goal_count], goal_id);
    *index_out = reg->goal_count;
    reg->goal_count += 1;
    reg->next_seq += 1;
    return ST_OK;
}

StatusCode reg_add_txn(Registry *reg, const char *txn_id, int64_t amount,
                       const char *category, const char *kind)
{
    RegTxn *txn = &reg->txns[reg->txn_count];
    strcpy(txn->kind, kind);
    txn->amount = amount;
    strcpy(txn->category, category);
    strcpy(reg->txn_ids[reg->txn_count], txn_id);
    reg->txn_count += 1;

    int slot = find_category(reg, category);
    if (slot < 0) {
        slot = reg->category_count;
        strcpy(reg->categories[slot].name, category);
        reg->categories[slot].income = 0;
        reg->categories[slot].expense = 0;
        reg->category_count += 1;
    }
    if (strcmp(kind, "INCOME") == 0) {
        reg->income_cents += amount;
        reg->categories[slot].income += amount;
    } else {
        reg->expense_cents += amount;
        reg->categories[slot].expense += amount;
    }
    return ST_OK;
}

int64_t reg_net(const Registry *reg)
{
    return reg->income_cents - reg->expense_cents;
}

int reg_goal_count(const Registry *reg)
{
    return reg->goal_count;
}

int reg_complete_count(const Registry *reg)
{
    int count = 0;
    for (int i = 0; i < reg->goal_count; i += 1) {
        if (dom_scale_bp(reg->goals[i].funded_cents, reg->goals[i].target_cents) >= BP_SCALE) {
            count += 1;
        }
    }
    return count;
}

void reg_top_expense(const Registry *reg, const char **name, int64_t *amount)
{
    const char *best_name = "none";
    int64_t best_amount = 0;
    for (int i = 0; i < reg->category_count; i += 1) {
        int64_t value = reg->categories[i].expense;
        if (value > best_amount ||
            (value == best_amount && value > 0 &&
             strcmp(reg->categories[i].name, best_name) < 0)) {
            best_name = reg->categories[i].name;
            best_amount = value;
        }
    }
    if (best_amount == 0) {
        *name = "none";
        *amount = 0;
        return;
    }
    *name = best_name;
    *amount = best_amount;
}

void reg_summarize(const Registry *reg, int64_t *sum_target, int64_t *sum_funded,
                   int64_t *sum_gap, int64_t *values, int *value_count)
{
    *sum_target = 0;
    *sum_funded = 0;
    *sum_gap = 0;
    *value_count = 0;
    for (int i = 0; i < reg->goal_count; i += 1) {
        const DomGoal *goal = &reg->goals[i];
        *sum_target += goal->target_cents;
        *sum_funded += goal->funded_cents;
        *sum_gap += dom_gap(goal->funded_cents, goal->target_cents);
        values[*value_count] = dom_scale_bp(goal->funded_cents, goal->target_cents);
        *value_count += 1;
    }
}
