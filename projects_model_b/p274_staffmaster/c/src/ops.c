#include "common.h"

void state_init(State *state) {
    reg_init(&state->registry);
    state->budget = 0;
    state->capacity = 0;
    state->initialized = false;
}

void state_free(State *state) {
    reg_free(&state->registry);
    state->budget = 0;
    state->capacity = 0;
    state->initialized = false;
}

bool state_snapshot(const State *state, Snapshot *out) {
    out->budget = state->budget;
    out->capacity = state->capacity;
    out->initialized = state->initialized;
    reg_clone(&state->registry, &out->registry);
    return true;
}

void state_restore(State *state, Snapshot *snapshot) {
    reg_free(&state->registry);
    state->registry = snapshot->registry;
    snapshot->registry.head = NULL;
    snapshot->registry.count = 0;
    state->budget = snapshot->budget;
    state->capacity = snapshot->capacity;
    state->initialized = snapshot->initialized;
}

void engine_init(Engine *engine) {
    state_init(&engine->state);
    jrn_init(&engine->journal);
}

void engine_free(Engine *engine) {
    state_free(&engine->state);
    jrn_free(&engine->journal);
}

StatusCode ops_init(Engine *engine, int64_t budget, int64_t capacity) {
    state_free(&engine->state);
    state_init(&engine->state);
    engine->state.budget = budget;
    engine->state.capacity = capacity;
    engine->state.initialized = true;
    jrn_clear(&engine->journal);
    printf("OK INIT budget=%" PRId64 " capacity=%" PRId64 "\n", budget, capacity);
    return ST_OK;
}

StatusCode ops_hire(Engine *engine, const char *eid, const char *role, int64_t skill, int64_t salary) {
    State *state = &engine->state;
    if (!state->initialized) return ST_STATE;
    if (reg_contains(&state->registry, eid)) return ST_DUP;
    if (state->registry.count >= (int)state->capacity) return ST_CAPACITY;
    int64_t cost = salary * 2;
    if (cost > state->budget) return ST_BUDGET;
    Employee employee;
    if (!dom_build(eid, role, skill, salary, &employee)) return ST_BAD_ARG;
    Snapshot saved;
    state_snapshot(state, &saved);
    state->budget -= cost;
    reg_add(&state->registry, &employee);
    jrn_record(&engine->journal, saved);
    printf("OK HIRE id=%s role=%s skill=%" PRId64 " salary=%" PRId64
        " cost=%" PRId64 " budget=%" PRId64 "\n",
        eid, role, skill, salary, cost, state->budget);
    if (employee.satisfaction < 60) printf("ALERT id=%s code=LOW_SAT\n", eid);
    return ST_OK;
}

StatusCode ops_train(Engine *engine, const char *eid, int64_t points) {
    State *state = &engine->state;
    if (!state->initialized) return ST_STATE;
    Employee *employee = reg_get(&state->registry, eid);
    if (employee == NULL) return ST_NOT_FOUND;
    int64_t cost = points * 10;
    if (cost > state->budget) return ST_BUDGET;
    Snapshot saved;
    state_snapshot(state, &saved);
    state->budget -= cost;
    employee->skill += points;
    if (employee->skill > 100) employee->skill = 100;
    employee->satisfaction += points / 2;
    if (employee->satisfaction > 100) employee->satisfaction = 100;
    employee->trained += points;
    jrn_record(&engine->journal, saved);
    printf("OK TRAIN id=%s skill=%" PRId64 " sat=%" PRId64 " cost=%" PRId64
        " budget=%" PRId64 "\n", eid, employee->skill, employee->satisfaction, cost, state->budget);
    if (employee->skill == 100) printf("ALERT id=%s code=SKILL_MAX\n", eid);
    return ST_OK;
}

StatusCode ops_assign(Engine *engine, const char *eid, const char *task, int64_t load) {
    State *state = &engine->state;
    if (!state->initialized) return ST_STATE;
    Employee *employee = reg_get(&state->registry, eid);
    if (employee == NULL) return ST_NOT_FOUND;
    Snapshot saved;
    state_snapshot(state, &saved);
    snprintf(employee->task, sizeof(employee->task), "%s", task);
    employee->load = load;
    employee->assignments++;
    jrn_record(&engine->journal, saved);
    printf("OK ASSIGN id=%s task=%s load=%" PRId64 " perf=%" PRId64 " status=%s\n",
        eid, task, load, dom_performance(employee), dom_status(employee));
    if (load > 80) printf("ALERT id=%s code=OVERLOAD\n", eid);
    return ST_OK;
}

StatusCode ops_review(Engine *engine, const char *eid, int64_t rating) {
    State *state = &engine->state;
    if (!state->initialized) return ST_STATE;
    Employee *employee = reg_get(&state->registry, eid);
    if (employee == NULL) return ST_NOT_FOUND;
    Snapshot saved;
    state_snapshot(state, &saved);
    employee->rating = rating;
    employee->satisfaction = (employee->satisfaction + rating) / 2;
    jrn_record(&engine->journal, saved);
    printf("OK REVIEW id=%s rating=%" PRId64 " sat=%" PRId64 " perf=%" PRId64 " status=%s\n",
        eid, rating, employee->satisfaction, dom_performance(employee), dom_status(employee));
    return ST_OK;
}

StatusCode ops_rollback(Engine *engine, int64_t steps) {
    Snapshot target;
    if (!jrn_rewind(&engine->journal, steps, &target)) return ST_JOURNAL;
    Snapshot before;
    state_snapshot(&engine->state, &before);
    state_restore(&engine->state, &target);
    jrn_record(&engine->journal, before);
    printf("OK ROLLBACK steps=%" PRId64 " count=%d budget=%" PRId64 "\n",
        steps, engine->state.registry.count, engine->state.budget);
    return ST_OK;
}
