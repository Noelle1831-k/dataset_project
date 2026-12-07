#include "app.h"

static int compare_id(const void *left, const void *right) {
    Employee *a = *(Employee **)left;
    Employee *b = *(Employee **)right;
    if (a->id < b->id) {
        return -1;
    }
    if (a->id > b->id) {
        return 1;
    }
    return 0;
}

void employee_copy(Employee *dst, const Employee *src) {
    int i = 0;
    dst->id = src->id;
    for (i = 0; i <= WORD_LEN; i++) {
        dst->role[i] = src->role[i];
        dst->task[i] = src->task[i];
    }
    dst->skill = src->skill;
    dst->perf = src->perf;
    dst->wage = src->wage;
    dst->trainings = src->trainings;
    dst->completed = src->completed;
    dst->priority = src->priority;
    dst->effort = src->effort;
}

void state_init(State *st, int budget, int capacity) {
    int i = 0;
    memset(st, 0, sizeof(State));
    st->budget = budget;
    st->capacity = capacity;
    st->step = 0;
    st->initialized = 1;
    st->emp_count = 0;
    st->hist_count = 0;
    for (i = 0; i < MAX_EMPLOYEES; i++) {
        st->employees[i].id = 0;
        st->employees[i].role[0] = '\0';
        st->employees[i].task[0] = '\0';
    }
}

Employee *find_employee(State *st, int emp_id) {
    int i = 0;
    for (i = 0; i < st->emp_count; i++) {
        if (st->employees[i].id == emp_id) {
            return &st->employees[i];
        }
    }
    return NULL;
}

int remove_employee(State *st, int emp_id) {
    int i = 0;
    int j = 0;
    for (i = 0; i < st->emp_count; i++) {
        if (st->employees[i].id == emp_id) {
            for (j = i; j < st->emp_count - 1; j++) {
                st->employees[j] = st->employees[j + 1];
            }
            st->emp_count--;
            return 1;
        }
    }
    return 0;
}

int collect_sorted(State *st, Employee **out) {
    int i = 0;
    for (i = 0; i < st->emp_count; i++) {
        out[i] = &st->employees[i];
    }
    if (st->emp_count > 1) {
        qsort(out, (size_t)st->emp_count, sizeof(Employee *), compare_id);
    }
    return st->emp_count;
}

int total_wage(State *st) {
    int total = 0;
    int i = 0;
    for (i = 0; i < st->emp_count; i++) {
        total += st->employees[i].wage;
    }
    return total;
}

int active_tasks(State *st) {
    int count = 0;
    int i = 0;
    for (i = 0; i < st->emp_count; i++) {
        if (strcmp(st->employees[i].task, "-") != 0) {
            count++;
        }
    }
    return count;
}
