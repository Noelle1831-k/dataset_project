#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
    registry->next_plan = 1;
}

bool reg_add_athlete(Registry *registry, const Athlete *athlete)
{
    if (reg_find_athlete(registry, athlete->id) != NULL
        || registry->athlete_count >= MAX_ATHLETES) {
        return false;
    }
    registry->athletes[registry->athlete_count] = *athlete;
    registry->athlete_count++;
    return true;
}

Athlete *reg_find_athlete(Registry *registry, const char *id)
{
    for (int i = 0; i < registry->athlete_count; i++) {
        if (strcmp(registry->athletes[i].id, id) == 0) {
            return &registry->athletes[i];
        }
    }
    return NULL;
}

Plan *reg_find_plan(Registry *registry, const char *id)
{
    for (int i = 0; i < registry->plan_count; i++) {
        if (strcmp(registry->plans[i].id, id) == 0) {
            return &registry->plans[i];
        }
    }
    return NULL;
}

bool reg_issue_plan_id(Registry *registry, char *out, size_t cap)
{
    if (registry->plan_count >= MAX_PLANS || cap < 6) {
        return false;
    }
    snprintf(out, cap, "P%04d", registry->next_plan);
    registry->next_plan++;
    return true;
}

bool reg_add_plan(Registry *registry, const Plan *plan)
{
    if (registry->plan_count >= MAX_PLANS
        || reg_find_plan(registry, plan->id) != NULL) {
        return false;
    }
    registry->plans[registry->plan_count] = *plan;
    registry->plan_count++;
    return true;
}

int reg_pending_count(const Registry *registry, const char *athlete_id)
{
    int count = 0;
    for (int i = 0; i < registry->plan_count; i++) {
        const Plan *plan = &registry->plans[i];
        if (strcmp(plan->athlete_id, athlete_id) == 0
            && plan->status == PLAN_PENDING) {
            count++;
        }
    }
    return count;
}

int reg_completed_plans(const Registry *registry, const char *athlete_id,
                        Plan *out, int cap)
{
    int count = 0;
    for (int i = 0; i < registry->plan_count && count < cap; i++) {
        const Plan *plan = &registry->plans[i];
        if (strcmp(plan->athlete_id, athlete_id) == 0
            && plan->status == PLAN_COMPLETED) {
            out[count] = *plan;
            count++;
        }
    }
    return count;
}

int reg_all_athletes(const Registry *registry, Athlete *out, int cap)
{
    int count = 0;
    for (int i = 0; i < registry->athlete_count && count < cap; i++) {
        out[count] = registry->athletes[i];
        count++;
    }
    return count;
}
