#include "app.h"

static const int PROG_COST[4] = {0, 50, 100, 150};
static const int PROG_SKILL[4] = {0, 4, 7, 10};
static const int PROG_PERF[4] = {0, 2, 3, 5};

static int clamp_value(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

int do_hire(State *st, int emp_id, const char *role, int skill, int wage) {
    Employee *emp = NULL;
    if (find_employee(st, emp_id) != NULL) {
        return ERR_DUP;
    }
    if (st->emp_count >= st->capacity) {
        return ERR_CAP;
    }
    history_record(st, "HIRE");
    emp = &st->employees[st->emp_count];
    memset(emp, 0, sizeof(Employee));
    emp->id = emp_id;
    strncpy(emp->role, role, WORD_LEN);
    emp->role[WORD_LEN] = '\0';
    emp->skill = skill;
    emp->perf = 50;
    emp->wage = wage;
    emp->trainings = 0;
    emp->completed = 0;
    strcpy(emp->task, "-");
    emp->priority = 0;
    emp->effort = 0;
    st->emp_count++;
    return ERR_NONE;
}

int do_assign(State *st, int emp_id, const char *task, int priority, int effort) {
    Employee *emp = find_employee(st, emp_id);
    if (emp == NULL) {
        return ERR_NOEMP;
    }
    if (strcmp(emp->task, "-") != 0) {
        return ERR_BUSY;
    }
    history_record(st, "ASSIGN");
    strncpy(emp->task, task, WORD_LEN);
    emp->task[WORD_LEN] = '\0';
    emp->priority = priority;
    emp->effort = effort;
    return ERR_NONE;
}

int do_feedback(State *st, int emp_id, int delta, int *perf_out) {
    Employee *emp = find_employee(st, emp_id);
    if (emp == NULL) {
        return ERR_NOEMP;
    }
    history_record(st, "FEEDBACK");
    emp->perf = clamp_value(emp->perf + delta, 0, 100);
    *perf_out = emp->perf;
    return ERR_NONE;
}

int do_train(State *st, int emp_id, int program, int *skill_out) {
    Employee *emp = find_employee(st, emp_id);
    int cost = 0;
    if (emp == NULL) {
        return ERR_NOEMP;
    }
    cost = PROG_COST[program];
    if (st->budget < cost) {
        return ERR_BUDGET;
    }
    history_record(st, "TRAIN");
    st->budget -= cost;
    emp->trainings++;
    emp->skill = clamp_value(emp->skill + PROG_SKILL[program], 0, 100);
    emp->perf = clamp_value(emp->perf + PROG_PERF[program], 0, 100);
    *skill_out = emp->skill;
    return ERR_NONE;
}

int do_fire(State *st, int emp_id) {
    if (find_employee(st, emp_id) == NULL) {
        return ERR_NOEMP;
    }
    history_record(st, "FIRE");
    remove_employee(st, emp_id);
    return ERR_NONE;
}

int do_tick(State *st, int *completed_out) {
    int payroll = total_wage(st);
    int completed_now = 0;
    int i = 0;
    if (payroll > st->budget) {
        return ERR_BUDGET;
    }
    history_record(st, "TICK");
    for (i = 0; i < st->emp_count; i++) {
        Employee *emp = &st->employees[i];
        if (strcmp(emp->task, "-") != 0) {
            int progress = 1 + emp->skill / 20;
            if (emp->effort <= progress) {
                int old_priority = emp->priority;
                strcpy(emp->task, "-");
                emp->priority = 0;
                emp->effort = 0;
                emp->completed++;
                emp->perf = clamp_value(emp->perf + 2 + old_priority * 2, 0, 100);
                completed_now++;
            } else {
                emp->effort -= progress;
            }
        } else {
            emp->perf = clamp_value(emp->perf - 1, 0, 100);
        }
    }
    st->budget -= payroll;
    st->step++;
    *completed_out = completed_now;
    return ERR_NONE;
}
