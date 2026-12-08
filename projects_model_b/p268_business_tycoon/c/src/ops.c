#include "common.h"

static void add_line(OutputLines *out, const char *text) {
    if (out->count < MAX_OUT_LINES) {
        snprintf(out->lines[out->count], OUT_LINE_SIZE, "%s", text);
        ++out->count;
    }
}

void ops_init(OpsEngine *engine, Journal *journal) {
    engine->journal = journal;
}

int64_t ops_capacity(const Employee *employees, int count) {
    int64_t total = 30;
    for (int index = 0; index < count; ++index) {
        int64_t weight = 2;
        if (employees[index].role == ROLE_OPS) {
            weight = 3;
        } else if (employees[index].role == ROLE_SALES) {
            weight = 4;
        }
        total += weight * employees[index].skill;
    }
    return total;
}

StatusCode ops_hire(State *state, Registry *registry, OpsEngine *engine,
                    const Employee *employee, OutputLines *out) {
    StatusCode status = dom_ensure(state);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, employee->id) != NULL) {
        return ST_EXISTS;
    }
    if (reg_count(registry) >= STAFF_LIMIT) {
        return ST_LIMIT;
    }
    status = jrn_record(engine->journal, state);
    if (status != ST_OK) {
        return status;
    }
    reg_add(registry, employee);
    char canonical[128];
    dom_canonical(employee, canonical, sizeof(canonical));
    char line[OUT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK HIRED %s staff=%d", canonical, reg_count(registry));
    add_line(out, line);
    return ST_OK;
}

StatusCode ops_update(State *state, Registry *registry, OpsEngine *engine,
                      const char *id, bool has_skill, int64_t skill,
                      bool has_salary, int64_t salary, OutputLines *out) {
    StatusCode status = dom_ensure(state);
    if (status != ST_OK) {
        return status;
    }
    Employee *employee = reg_find(registry, id);
    if (employee == NULL) {
        return ST_NOT_FOUND;
    }
    if (!has_skill && !has_salary) {
        return ST_BAD_ARG;
    }
    status = jrn_record(engine->journal, state);
    if (status != ST_OK) {
        return status;
    }
    if (has_skill) {
        employee->skill = skill;
    }
    if (has_salary) {
        employee->salary = salary;
    }
    char canonical[128];
    char line[OUT_LINE_SIZE];
    dom_canonical(employee, canonical, sizeof(canonical));
    snprintf(line, sizeof(line), "OK UPDATED %s staff=%d", canonical, reg_count(registry));
    add_line(out, line);
    return ST_OK;
}

StatusCode ops_remove(State *state, Registry *registry, OpsEngine *engine,
                      const char *id, OutputLines *out) {
    StatusCode status = dom_ensure(state);
    if (status != ST_OK) {
        return status;
    }
    if (reg_find(registry, id) == NULL) {
        return ST_NOT_FOUND;
    }
    status = jrn_record(engine->journal, state);
    if (status != ST_OK) {
        return status;
    }
    reg_remove(registry, id, NULL);
    char line[OUT_LINE_SIZE];
    snprintf(line, sizeof(line), "OK REMOVED id=%s staff=%d", id, reg_count(registry));
    add_line(out, line);
    return ST_OK;
}

StatusCode ops_step(State *state, Registry *registry, OpsEngine *engine,
                    int64_t demand, int64_t price, int64_t marketing,
                    OutputLines *out) {
    StatusCode status = dom_ensure(state);
    Employee sorted[STAFF_LIMIT];
    if (status != ST_OK) {
        return status;
    }
    status = jrn_record(engine->journal, state);
    if (status != ST_OK) {
        return status;
    }
    int count = reg_collect(registry, sorted);
    int64_t capacity = ops_capacity(sorted, count);
    int64_t reach = demand + marketing / 25;
    int64_t sold = reach < capacity ? reach : capacity;
    if (price > 50) {
        sold = sold * 50 / price;
    }
    int64_t revenue = sold * price;
    int64_t cost = reg_payroll(registry) + marketing;
    state->capital += revenue - cost;
    state->total_revenue += revenue;
    state->total_cost += cost;
    state->turn += 1;
    char line[OUT_LINE_SIZE];
    snprintf(line, sizeof(line),
             "OK STEP turn=%" PRId64 " sold=%" PRId64 " revenue=%" PRId64
             " cost=%" PRId64 " capital=%" PRId64,
             state->turn, sold, revenue, cost, state->capital);
    add_line(out, line);
    if (count == 0) {
        add_line(out, "ALERT NO_STAFF");
    }
    if (state->capital < 0) {
        add_line(out, "ALERT LOW_CAPITAL");
    }
    if (reach > capacity && sold == capacity) {
        add_line(out, "ALERT CAPACITY_LIMIT");
    }
    return ST_OK;
}
