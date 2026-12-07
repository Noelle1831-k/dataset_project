#include "app.h"

static void copy_text(char *dst, const char *src, size_t capacity) {
    size_t length = strlen(src);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(dst, src, length);
    dst[length] = '\0';
}

static void blank_entry(UndoEntry *entry, const char *op) {
    memset(entry, 0, sizeof(UndoEntry));
    copy_text(entry->op, op, sizeof(entry->op));
    entry->start = -1;
}

const char *add_task(Store *st, const char *id, const char *title, long long priority,
                     long long duration, long long deadline) {
    if (find_task(st, id) != NULL) {
        return "DUP";
    }
    if (st->task_count >= MAX_TASKS) {
        return "FULL";
    }
    Task *task = &st->tasks[st->task_count];
    memset(task, 0, sizeof(Task));
    copy_text(task->id, id, ID_LEN);
    copy_text(task->title, title, TITLE_LEN);
    task->priority = priority;
    task->duration = duration;
    task->deadline = deadline;
    task->start = -1;
    st->task_count += 1;
    UndoEntry entry;
    blank_entry(&entry, "ADD");
    copy_text(entry.id, id, ID_LEN);
    record_undo(st, &entry);
    return NULL;
}

const char *delete_task(Store *st, const char *id) {
    int index = find_index(st, id);
    if (index < 0) {
        return "NOENT";
    }
    Task *task = &st->tasks[index];
    UndoEntry entry;
    blank_entry(&entry, "DEL");
    copy_text(entry.id, task->id, ID_LEN);
    copy_text(entry.title, task->title, TITLE_LEN);
    entry.priority = task->priority;
    entry.duration = task->duration;
    entry.deadline = task->deadline;
    entry.start = task->start;
    record_undo(st, &entry);
    for (int i = index; i + 1 < st->task_count; i += 1) {
        st->tasks[i] = st->tasks[i + 1];
    }
    st->task_count -= 1;
    return NULL;
}

const char *place_task(Store *st, const char *id, long long start, const char *op) {
    Task *task = find_task(st, id);
    if (task == NULL) {
        return "NOENT";
    }
    if (start < st->open_min || start + task->duration > st->close_min) {
        return "HOURS";
    }
    if (!slot_free(st, start, start + task->duration, id)) {
        return "OVERLAP";
    }
    if (task->start == start) {
        return "STATE";
    }
    long long previous = task->start;
    task->start = start;
    UndoEntry entry;
    blank_entry(&entry, op);
    copy_text(entry.id, id, ID_LEN);
    entry.start = previous;
    record_undo(st, &entry);
    return NULL;
}

const char *set_hours(Store *st, long long open_min, long long close_min) {
    if (open_min < 0 || open_min >= close_min || close_min > 1440) {
        return "ARG";
    }
    if (breaks_outside(st, open_min, close_min)) {
        return "STATE";
    }
    if (placements_outside(st, open_min, close_min)) {
        return "STATE";
    }
    long long old_open = st->open_min;
    long long old_close = st->close_min;
    st->open_min = open_min;
    st->close_min = close_min;
    UndoEntry entry;
    blank_entry(&entry, "HOURS");
    entry.open_min = old_open;
    entry.close_min = old_close;
    record_undo(st, &entry);
    return NULL;
}

const char *add_break(Store *st, long long start, long long end) {
    if (start < st->open_min || end > st->close_min || start >= end) {
        return "HOURS";
    }
    if (break_overlap(st, start, end)) {
        return "OVERLAP";
    }
    for (int i = 0; i < st->task_count; i += 1) {
        Task *task = &st->tasks[i];
        if (task->start < 0) {
            continue;
        }
        if (start < task->start + task->duration && task->start < end) {
            return "OVERLAP";
        }
    }
    if (st->break_count >= MAX_BREAKS) {
        return "FULL";
    }
    st->breaks[st->break_count].start = start;
    st->breaks[st->break_count].end = end;
    st->break_count += 1;
    UndoEntry entry;
    blank_entry(&entry, "BREAK");
    entry.index = st->break_count - 1;
    record_undo(st, &entry);
    return NULL;
}

long long overrun_minutes(const Task *task) {
    long long end = task->start + task->duration;
    if (end > task->deadline) {
        return end - task->deadline;
    }
    return 0;
}
