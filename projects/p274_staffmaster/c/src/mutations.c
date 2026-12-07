#include "app.h"

bool require_ready(const State *state) {
    if (!state->ready) {
        set_error("STATE");
        return false;
    }
    return true;
}

bool cmd_hire(State *state, char words[][MAX_TOKEN], int nwords) {
    if (!require_ready(state)) {
        return false;
    }
    if (nwords != 7) {
        set_error("ARG");
        return false;
    }
    if (!valid_token(words[1]) || !valid_token(words[2])) {
        set_error("TOKEN");
        return false;
    }
    if (find_employee(state, words[1]) >= 0) {
        set_error("DUP");
        return false;
    }
    if (state->count >= state->capacity) {
        set_error("FULL");
        return false;
    }
    char role[MAX_TOKEN];
    if (!parse_role(words[3], role)) {
        return false;
    }
    int skill = 0;
    int salary = 0;
    int morale = 0;
    if (!parse_int(words[4], 0, 100, &skill)
        || !parse_int(words[5], 1, 5000, &salary)
        || !parse_int(words[6], 0, 100, &morale)) {
        return false;
    }
    Employee employee;
    memset(&employee, 0, sizeof(employee));
    snprintf(employee.eid, sizeof(employee.eid), "%s", words[1]);
    snprintf(employee.name, sizeof(employee.name), "%s", words[2]);
    snprintf(employee.role, sizeof(employee.role), "%s", role);
    employee.skill = skill;
    employee.salary = salary;
    employee.morale = morale;
    snprintf(employee.task, sizeof(employee.task), "%s", "IDLE");
    employee.hours = 40;
    add_employee(state, &employee);
    return true;
}

bool cmd_act(State *state, char words[][MAX_TOKEN], int nwords) {
    if (!require_ready(state)) {
        return false;
    }
    if (nwords < 4) {
        set_error("ARG");
        return false;
    }
    int index = find_employee(state, words[1]);
    if (index < 0) {
        set_error("ID");
        return false;
    }
    Employee *employee = &state->employees[index];
    char action[MAX_TOKEN];
    normalize_upper(words[2], action);
    if (strcmp(action, "TRAIN") == 0) {
        if (nwords != 4) {
            set_error("ARG");
            return false;
        }
        int amount = 0;
        if (!parse_int(words[3], 1, 20, &amount)) {
            return false;
        }
        if (employee->skill >= 100) {
            set_error("LIMIT");
            return false;
        }
        int cost = amount * 75;
        if (state->budget < cost) {
            set_error("FUNDS");
            return false;
        }
        state->budget -= cost;
        employee->skill = clamp_int(employee->skill + amount, 0, 100);
        return true;
    }
    if (strcmp(action, "FEEDBACK") == 0) {
        if (nwords != 4) {
            set_error("ARG");
            return false;
        }
        int delta = 0;
        if (!parse_int(words[3], -20, 20, &delta)) {
            return false;
        }
        employee->morale = clamp_int(employee->morale + delta, 0, 100);
        return true;
    }
    if (strcmp(action, "ASSIGN") == 0) {
        if (nwords != 5) {
            set_error("ARG");
            return false;
        }
        char task[MAX_TOKEN];
        if (!parse_task(words[3], task)) {
            return false;
        }
        int hours = 0;
        if (!parse_int(words[4], 1, 80, &hours)) {
            return false;
        }
        snprintf(employee->task, sizeof(employee->task), "%s", task);
        employee->hours = hours;
        return true;
    }
    set_error("ACTION");
    return false;
}

bool cmd_fire(State *state, const char *eid) {
    if (!require_ready(state)) {
        return false;
    }
    int index = find_employee(state, eid);
    if (index < 0) {
        set_error("ID");
        return false;
    }
    remove_at(state, index);
    return true;
}

bool cmd_tick(State *state, int weeks, int *payroll) {
    if (!require_ready(state)) {
        return false;
    }
    int total = payroll_total(state);
    int cost = total * weeks;
    if (state->budget < cost) {
        set_error("FUNDS");
        return false;
    }
    int week = 0;
    while (week < weeks) {
        int i = 0;
        while (i < state->count) {
            Employee *employee = &state->employees[i];
            int fatigue = 1;
            if (employee->hours > 50) {
                fatigue += 2;
            } else if (employee->hours >= 30) {
                fatigue += 1;
            }
            if (employee->morale < 25) {
                fatigue += 1;
            }
            employee->morale = clamp_int(employee->morale - fatigue, 0, 100);
            if (strcmp(employee->task, "IDLE") != 0) {
                employee->skill = clamp_int(employee->skill + employee->hours / 16, 0, 100);
            }
            i += 1;
        }
        state->budget -= total;
        state->week += 1;
        week += 1;
    }
    *payroll = total;
    return true;
}
