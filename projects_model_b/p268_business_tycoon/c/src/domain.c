#include "common.h"

static const char *const ROLE_NAMES[] = {"ENG", "SALES", "OPS"};
static const Role ROLE_VALUES[] = {ROLE_ENG, ROLE_SALES, ROLE_OPS};

void dom_reset(State *state, int64_t capital) {
    state->capital = capital;
    state->turn = 0;
    state->initialized = true;
    state->total_revenue = 0;
    state->total_cost = 0;
    state->staff_count = 0;
}

void dom_snapshot(const State *state, Snapshot *snapshot) {
    *snapshot = *state;
}

void dom_restore(State *state, const Snapshot *snapshot) {
    *state = *snapshot;
}

StatusCode dom_ensure(const State *state) {
    return state->initialized ? ST_OK : ST_UNINIT;
}

const char *dom_role_name(Role role) {
    switch (role) {
    case ROLE_ENG:
        return "ENG";
    case ROLE_SALES:
        return "SALES";
    case ROLE_OPS:
        return "OPS";
    }
    return "ENG";
}

StatusCode dom_create_employee(const char *id, const char *role,
                               const char *skill, const char *salary,
                               Employee *employee) {
    StatusCode status = lex_parse_id(id, employee->id);
    if (status != ST_OK) {
        return status;
    }
    char role_text[16];
    status = lex_parse_choice(role, ROLE_NAMES, 3, role_text, sizeof(role_text));
    if (status != ST_OK) {
        return status;
    }
    bool matched = false;
    for (int index = 0; index < 3; ++index) {
        if (strcmp(role_text, ROLE_NAMES[index]) == 0) {
            employee->role = ROLE_VALUES[index];
            matched = true;
        }
    }
    if (!matched) {
        return ST_BAD_ARG;
    }
    status = lex_parse_int(skill, 0, 100, &employee->skill);
    if (status != ST_OK) {
        return status;
    }
    return lex_parse_int(salary, 0, 100000, &employee->salary);
}

void dom_canonical(const Employee *employee, char *out, size_t out_size) {
    snprintf(out, out_size, "id=%s role=%s skill=%" PRId64 " salary=%" PRId64,
             employee->id, dom_role_name(employee->role), employee->skill,
             employee->salary);
}

int64_t dom_validate_capital(const char *text, StatusCode *status) {
    int64_t value = 0;
    *status = lex_parse_int(text, 0, INT64_C(1000000000), &value);
    return value;
}
