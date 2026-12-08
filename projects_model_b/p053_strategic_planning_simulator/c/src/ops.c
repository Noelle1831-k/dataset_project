#include "common.h"

void ops_init_engine(Scenario *scenario) {
    memset(scenario, 0, sizeof(Scenario));
    reg_init(&scenario->registry);
    jrn_init(&scenario->journal);
}

void ops_free_engine(Scenario *scenario) {
    reg_free(&scenario->registry);
    jrn_free(&scenario->journal);
}

StatusCode ops_init(Scenario *scenario, const char *name, int64_t budget, int64_t target,
                    char *out, size_t cap) {
    if (scenario->initialized) {
        return ST_STATE;
    }
    scenario->initialized = true;
    snprintf(scenario->name, sizeof(scenario->name), "%s", name);
    scenario->budget = budget;
    scenario->target = target;
    scenario->turn = 0;
    snprintf(out, cap, "INIT name=%s budget=%" PRId64 " target=%" PRId64 " turn=0",
             name, budget, target);
    return ST_OK;
}

StatusCode ops_register(Scenario *scenario, const char *pid, const char *sector,
                        int64_t priority, int64_t cost, char *out, size_t cap) {
    if (!scenario->initialized) {
        return ST_STATE;
    }
    if (reg_get(&scenario->registry, pid) != NULL) {
        return ST_CONFLICT;
    }
    Plan plan;
    memset(&plan, 0, sizeof(plan));
    snprintf(plan.pid, sizeof(plan.pid), "%s", pid);
    snprintf(plan.sector, sizeof(plan.sector), "%s", sector);
    plan.priority = priority;
    plan.cost = cost;
    StatusCode status = reg_add(&scenario->registry, &plan);
    if (status != ST_OK) {
        return status;
    }
    snprintf(out, cap, "REGISTERED id=%s sector=%s priority=%" PRId64 " cost=%" PRId64,
             pid, sector, priority, cost);
    return ST_OK;
}

StatusCode ops_act(Scenario *scenario, const char *pid, int64_t amount,
                   char *out, size_t cap) {
    if (!scenario->initialized) {
        return ST_STATE;
    }
    Plan *plan = reg_get(&scenario->registry, pid);
    if (plan == NULL) {
        return ST_NOT_FOUND;
    }
    if (strcmp(dom_plan_status(plan), "complete") == 0) {
        return ST_CONFLICT;
    }
    if (amount > scenario->budget) {
        return ST_BUDGET;
    }
    int64_t applied = dom_effective_gain(amount, plan->sector);
    int64_t remaining = plan->cost - plan->progress;
    if (applied > remaining) {
        applied = remaining;
    }
    Transaction entry;
    snprintf(entry.pid, sizeof(entry.pid), "%s", pid);
    entry.progress_before = plan->progress;
    entry.spent_before = plan->spent;
    entry.budget_before = scenario->budget;
    entry.turn_before = scenario->turn;
    entry.amount = amount;
    StatusCode status = jrn_record(&scenario->journal, &entry);
    if (status != ST_OK) {
        return status;
    }
    plan->progress += applied;
    plan->spent += amount;
    scenario->budget -= amount;
    scenario->turn += 1;
    snprintf(out, cap, "ACT id=%s turn=%" PRId64 " progress=%" PRId64
             " applied=%" PRId64 " budget=%" PRId64 " status=%s",
             pid, scenario->turn, plan->progress, applied, scenario->budget,
             dom_plan_status(plan));
    return ST_OK;
}

StatusCode ops_undo(Scenario *scenario, int64_t steps, char *out, size_t cap) {
    if (!scenario->initialized) {
        return ST_STATE;
    }
    if (steps < 1 || (size_t)steps > jrn_depth(&scenario->journal)) {
        return ST_UNDO;
    }
    int64_t index;
    for (index = 0; index < steps; index++) {
        Transaction entry;
        if (jrn_pop(&scenario->journal, &entry) != ST_OK) {
            return ST_UNDO;
        }
        Plan *plan = reg_get(&scenario->registry, entry.pid);
        if (plan == NULL) {
            return ST_STATE;
        }
        plan->progress = entry.progress_before;
        plan->spent = entry.spent_before;
        scenario->budget = entry.budget_before;
        scenario->turn = entry.turn_before;
    }
    snprintf(out, cap, "UNDO steps=%" PRId64 " budget=%" PRId64 " turn=%" PRId64
             " remaining=%zu", steps, scenario->budget, scenario->turn,
             jrn_depth(&scenario->journal));
    return ST_OK;
}
