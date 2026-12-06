#include "app.h"

void copy_text(char *dst, size_t size, const char *src) {
    size_t i = 0;
    while (i + 1 < size && src[i] != '\0') {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

Employee *find_emp(Store *st, int eid) {
    int i = 0;
    for (i = 0; i < st->emp_count; i += 1) {
        if (st->emps[i].id == eid) {
            return &st->emps[i];
        }
    }
    return NULL;
}

Task *find_task(Store *st, int tid) {
    int i = 0;
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].id == tid) {
            return &st->tasks[i];
        }
    }
    return NULL;
}

void insert_emp(Store *st, const Employee *emp) {
    if (st->emp_count < MAX_EMPS) {
        st->emps[st->emp_count] = *emp;
        st->emp_count += 1;
    }
}

void insert_task(Store *st, const Task *task) {
    if (st->task_count < MAX_TASKS) {
        st->tasks[st->task_count] = *task;
        st->task_count += 1;
    }
}

int delete_emp(Store *st, int eid) {
    int i = 0;
    int j = 0;
    for (i = 0; i < st->emp_count; i += 1) {
        if (st->emps[i].id != eid) {
            continue;
        }
        for (j = i + 1; j < st->emp_count; j += 1) {
            st->emps[j - 1] = st->emps[j];
        }
        st->emp_count -= 1;
        return 1;
    }
    return 0;
}

int delete_task(Store *st, int tid) {
    int i = 0;
    int j = 0;
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].id != tid) {
            continue;
        }
        for (j = i + 1; j < st->task_count; j += 1) {
            st->tasks[j - 1] = st->tasks[j];
        }
        st->task_count -= 1;
        return 1;
    }
    return 0;
}

int emp_load(Store *st, int eid) {
    int total = 0;
    int i = 0;
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].emp == eid && st->tasks[i].pct < 100) {
            total += st->tasks[i].hours;
        }
    }
    return total;
}

int emp_active_count(Store *st, int eid) {
    int count = 0;
    int i = 0;
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].emp == eid && st->tasks[i].pct < 100) {
            count += 1;
        }
    }
    return count;
}

int emp_has_skill(const Employee *emp, const char *skill) {
    int i = 0;
    for (i = 0; i < emp->skill_count; i += 1) {
        if (strcmp(emp->skills[i], skill) == 0) {
            return 1;
        }
    }
    return 0;
}

int util_bp(int load, int capacity) {
    long long scaled = 0;
    if (capacity <= 0 || load <= 0) {
        return 0;
    }
    scaled = (long long)load * 10000LL;
    return (int)(scaled / (long long)capacity);
}

const char *task_state(const Task *task) {
    if (task->pct >= 100) {
        return "DONE";
    }
    return "OPEN";
}

static int emp_before(const Employee *left, const Employee *right) {
    return left->id < right->id;
}

static int task_id_before(const Task *left, const Task *right) {
    return left->id < right->id;
}

static int task_emp_before(const Task *left, const Task *right) {
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    return left->id < right->id;
}

static int task_overdue_before(const Task *left, const Task *right) {
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    return left->id < right->id;
}

static int task_search_before(const Task *left, const Task *right) {
    if (left->priority != right->priority) {
        return left->priority > right->priority;
    }
    if (left->deadline != right->deadline) {
        return left->deadline < right->deadline;
    }
    return left->id < right->id;
}

static void insertion_sort_emps(Employee **rows, int n) {
    int i = 0;
    int j = 0;
    for (i = 1; i < n; i += 1) {
        Employee *key = rows[i];
        j = i - 1;
        while (j >= 0 && !emp_before(rows[j], key)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

static void insertion_sort_tasks(Task **rows, int n, int (*before)(const Task *, const Task *)) {
    int i = 0;
    int j = 0;
    for (i = 1; i < n; i += 1) {
        Task *key = rows[i];
        j = i - 1;
        while (j >= 0 && !before(rows[j], key)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

void sort_emps_by_id(Employee **rows, int n) {
    insertion_sort_emps(rows, n);
}

void sort_tasks_by_id(Task **rows, int n) {
    insertion_sort_tasks(rows, n, task_id_before);
}

void sort_tasks_emp_view(Task **rows, int n) {
    insertion_sort_tasks(rows, n, task_emp_before);
}

void sort_tasks_overdue(Task **rows, int n) {
    insertion_sort_tasks(rows, n, task_overdue_before);
}

void sort_tasks_search(Task **rows, int n) {
    insertion_sort_tasks(rows, n, task_search_before);
}
