#include "common.h"

void dom_plan_init(Plan *plan, const char *id, int64_t income, int64_t goal) {
    strcpy(plan->id, id);
    plan->income = income;
    plan->goal = goal;
    plan->records = NULL;
    plan->record_count = 0;
    plan->record_capacity = 0;
}

void dom_plan_free(Plan *plan) {
    free(plan->records);
    plan->records = NULL;
    plan->record_count = 0;
    plan->record_capacity = 0;
}

void dom_plan_clone(const Plan *source, Plan *target) {
    dom_plan_init(target, source->id, source->income, source->goal);
    if (source->record_count == 0) return;
    target->records = malloc(source->record_count * sizeof(Transaction));
    if (target->records == NULL) exit(1);
    memcpy(target->records, source->records, source->record_count * sizeof(Transaction));
    target->record_count = source->record_count;
    target->record_capacity = source->record_count;
}

void dom_add_record(Plan *plan, const char *kind, const char *category, int64_t amount) {
    if (plan->record_count == plan->record_capacity) {
        size_t capacity = plan->record_capacity == 0 ? 4 : plan->record_capacity * 2;
        Transaction *grown = realloc(plan->records, capacity * sizeof(Transaction));
        if (grown == NULL) exit(1);
        plan->records = grown;
        plan->record_capacity = capacity;
    }
    Transaction *entry = &plan->records[plan->record_count++];
    strcpy(entry->kind, kind);
    strcpy(entry->category, category);
    entry->amount = amount;
}

int64_t dom_savings_credit(int64_t remaining, int64_t goal) {
    int64_t available = remaining > 0 ? remaining : 0;
    if (goal == 0) return available;
    return available < goal ? available : goal;
}

const char *dom_status(int64_t income, int64_t expenses, int64_t goal, int64_t credit) {
    if (expenses > income) return "over";
    if (income == 0 && expenses == 0) return "empty";
    if (goal > 0 && credit >= goal) return "goal_met";
    if (income > 0 && (expenses * 10000) / income >= 8000) return "warning";
    return "ok";
}
