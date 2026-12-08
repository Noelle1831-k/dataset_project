#include "common.h"

static bool copy_text(char *dst, size_t capacity, const char *src) {
    size_t len = strlen(src);
    if (len >= capacity) {
        return false;
    }
    memcpy(dst, src, len + 1);
    return true;
}

void registry_init(Registry *reg) {
    memset(reg, 0, sizeof(*reg));
}

int find_task(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->n_tasks; ++i) {
        if (strcmp(reg->tasks[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

int find_habit(const Registry *reg, const char *id) {
    int i;
    for (i = 0; i < reg->n_habits; ++i) {
        if (strcmp(reg->habits[i].id, id) == 0) {
            return i;
        }
    }
    return -1;
}

const DomSlot *find_overlap(const Registry *reg, int64_t start, int64_t end) {
    int i;
    for (i = 0; i < reg->n_slots; ++i) {
        if (start < slot_end(&reg->slots[i]) && reg->slots[i].start < end) {
            return &reg->slots[i];
        }
    }
    return NULL;
}

bool add_task(Registry *reg, const DomTask *task) {
    DomTask *dst;
    if (reg->n_tasks >= MAX_TASKS) {
        return false;
    }
    dst = &reg->tasks[reg->n_tasks];
    if (!copy_text(dst->id, sizeof(dst->id), task->id) ||
        !copy_text(dst->title, sizeof(dst->title), task->title)) {
        return false;
    }
    dst->priority = task->priority;
    dst->estimate = task->estimate;
    dst->deadline = task->deadline;
    dst->done = task->done;
    ++reg->n_tasks;
    return true;
}

bool add_habit(Registry *reg, const DomHabit *habit) {
    DomHabit *dst;
    if (reg->n_habits >= MAX_HABITS) {
        return false;
    }
    dst = &reg->habits[reg->n_habits];
    if (!copy_text(dst->id, sizeof(dst->id), habit->id)) {
        return false;
    }
    dst->target = habit->target;
    dst->checks = habit->checks;
    dst->streak = habit->streak;
    dst->best = habit->best;
    ++reg->n_habits;
    return true;
}

bool add_slot(Registry *reg, const char *task_id, int64_t start, int64_t minutes) {
    DomSlot *dst;
    if (reg->n_slots >= MAX_SLOTS) {
        return false;
    }
    dst = &reg->slots[reg->n_slots];
    if (!copy_text(dst->task_id, sizeof(dst->task_id), task_id)) {
        return false;
    }
    dst->start = start;
    dst->minutes = minutes;
    ++reg->n_slots;
    return true;
}

void remove_task(Registry *reg, int task_index) {
    int i;
    int write_at;
    char removed_id[17];
    if (task_index < 0 || task_index >= reg->n_tasks) {
        return;
    }
    memcpy(removed_id, reg->tasks[task_index].id, sizeof(removed_id));
    for (i = task_index; i < reg->n_tasks - 1; ++i) {
        reg->tasks[i] = reg->tasks[i + 1];
    }
    --reg->n_tasks;
    write_at = 0;
    for (i = 0; i < reg->n_slots; ++i) {
        if (strcmp(reg->slots[i].task_id, removed_id) != 0) {
            reg->slots[write_at++] = reg->slots[i];
        }
    }
    reg->n_slots = write_at;
}

void out_init(OutBuf *out) {
    out->n = 0;
}

void out_add(OutBuf *out, const char *line) {
    size_t len;
    if (out->n >= OUT_ROWS) {
        return;
    }
    len = strlen(line);
    if (len >= OUT_COLS) {
        len = OUT_COLS - 1;
    }
    memcpy(out->lines[out->n], line, len);
    out->lines[out->n][len] = '\0';
    ++out->n;
}

void out_error(OutBuf *out, const char *code) {
    char line[OUT_COLS];
    snprintf(line, sizeof(line), "ERR %s", code);
    out_add(out, line);
}
