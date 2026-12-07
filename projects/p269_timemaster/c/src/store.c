#include "app.h"

void state_init(State *st, int capacity) {
    st->capacity = capacity;
    st->day = 1;
    st->score = 0;
    st->used = 0;
    st->count = 0;
    memset(st->tasks, 0, sizeof(st->tasks));
}

Task *find_task(State *st, const char *id) {
    for (int i = 0; i < st->count; i++) {
        if (strcmp(st->tasks[i].id, id) == 0) {
            return &st->tasks[i];
        }
    }
    return NULL;
}

void task_make(Task *task, const char *id, int prio, int minutes, int deadline,
               const char *tag) {
    memset(task, 0, sizeof(Task));
    strncpy(task->id, id, MAX_ID);
    task->id[MAX_ID] = '\0';
    strncpy(task->tag, tag, MAX_TAG);
    task->tag[MAX_TAG] = '\0';
    task->prio = prio;
    task->minutes = minutes;
    task->deadline = deadline;
    task->spent = 0;
    task->rem = minutes;
    task->state = ST_ACTIVE;
}

void state_copy(State *dst, const State *src) {
    dst->capacity = src->capacity;
    dst->day = src->day;
    dst->score = src->score;
    dst->used = src->used;
    dst->count = src->count;
    for (int i = 0; i < src->count; i++) {
        dst->tasks[i] = src->tasks[i];
    }
}

void state_restore(State *dst, const State *src) {
    state_copy(dst, src);
}

int count_state(const State *st, TaskState wanted) {
    int total = 0;
    for (int i = 0; i < st->count; i++) {
        if (st->tasks[i].state == wanted) {
            total++;
        }
    }
    return total;
}

int active_count(const State *st) {
    return count_state(st, ST_ACTIVE);
}
