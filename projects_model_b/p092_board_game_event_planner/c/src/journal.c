#include "common.h"

static JournalStack *find_stack(Journal *journal, const char *event_id)
{
    for (int index = 0; index < journal->count; index += 1) {
        if (strcmp(journal->stacks[index].event_id, event_id) == 0) {
            return &journal->stacks[index];
        }
    }
    return NULL;
}

void jrn_init(Journal *journal)
{
    journal->count = 0;
}

StatusCode jrn_record(Journal *journal, const char *event_id, const Plan *plan)
{
    JournalStack *stack = find_stack(journal, event_id);
    if (stack == NULL) {
        if (journal->count >= MAX_EVENTS) {
            return ST_LIMIT;
        }
        stack = &journal->stacks[journal->count];
        snprintf(stack->event_id, sizeof(stack->event_id), "%s", event_id);
        stack->count = 0;
        journal->count += 1;
    }
    if (stack->count >= MAX_PLANS) {
        return ST_LIMIT;
    }
    stack->plans[stack->count] = *plan;
    stack->count += 1;
    return ST_OK;
}

void jrn_drop(Journal *journal, const char *event_id, int64_t seq)
{
    JournalStack *stack = find_stack(journal, event_id);
    if (stack == NULL) {
        return;
    }
    for (int index = 0; index < stack->count; index += 1) {
        if (stack->plans[index].seq == seq) {
            for (int pos = index + 1; pos < stack->count; pos += 1) {
                stack->plans[pos - 1] = stack->plans[pos];
            }
            stack->count -= 1;
            return;
        }
    }
}

bool jrn_undo(Journal *journal, const char *event_id, Plan *result)
{
    JournalStack *stack = find_stack(journal, event_id);
    if (stack == NULL || stack->count == 0) {
        return false;
    }
    stack->count -= 1;
    *result = stack->plans[stack->count];
    return true;
}
