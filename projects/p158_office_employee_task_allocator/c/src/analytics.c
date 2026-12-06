#include "app.h"

void print_task(const Task *task) {
    char holder[16];
    if (task->emp >= 0) {
        snprintf(holder, sizeof(holder), "%d", task->emp);
    } else {
        copy_text(holder, sizeof(holder), "-");
    }
    printf("TASK %d %s %s h=%d p=%d d=%d emp=%s pct=%d state=%s\n", task->id, task->title,
           task->skill, task->hours, task->priority, task->deadline, holder, task->pct,
           task_state(task));
}

int priority_sum(Store *st) {
    int total = 0;
    int i = 0;
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].emp >= 0 && st->tasks[i].pct < 100) {
            total += st->tasks[i].priority;
        }
    }
    return total;
}

int avg_priority_bp(Store *st) {
    int active_assigned = 0;
    int total = 0;
    long long scaled = 0;
    int i = 0;
    for (i = 0; i < st->task_count; i += 1) {
        if (st->tasks[i].emp >= 0 && st->tasks[i].pct < 100) {
            active_assigned += 1;
            total += st->tasks[i].priority;
        }
    }
    if (active_assigned == 0) {
        return 0;
    }
    scaled = (long long)total * 100LL;
    return (int)(scaled / (long long)active_assigned);
}

void print_stats(Store *st, int day) {
    int total_load = 0;
    int total_cap = 0;
    int at_cap = 0;
    int opened = 0;
    int done = 0;
    int unassigned = 0;
    int overdue = 0;
    int i = 0;
    for (i = 0; i < st->emp_count; i += 1) {
        int load = emp_load(st, st->emps[i].id);
        total_load += load;
        total_cap += st->emps[i].cap;
        if (load >= st->emps[i].cap) {
            at_cap += 1;
        }
    }
    for (i = 0; i < st->task_count; i += 1) {
        Task *task = &st->tasks[i];
        if (task->pct >= 100) {
            done += 1;
            continue;
        }
        opened += 1;
        if (task->emp < 0) {
            unassigned += 1;
        }
        if (task->deadline < day) {
            overdue += 1;
        }
    }
    printf("STATS day=%d\n", day);
    printf("EMP=%d TASK=%d\n", st->emp_count, st->task_count);
    printf("OPEN=%d DONE=%d UNASSIGNED=%d\n", opened, done, unassigned);
    printf("OVERDUE=%d AT_CAP=%d\n", overdue, at_cap);
    printf("LOAD=%d CAP=%d UTIL=%d\n", total_load, total_cap, util_bp(total_load, total_cap));
    printf("PRIORITY=%d AVG_PRIORITY=%d\n", priority_sum(st), avg_priority_bp(st));
}
