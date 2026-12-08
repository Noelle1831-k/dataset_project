#include "common.h"

static const char *const STATUS_TEXT[] = {"TODO", "DOING", "DONE", "BLOCKED"};

static bool str_ieq(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return false;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

void dom_make_task(Task *out, const char *id, const char *title, int64_t prio, int64_t est, int64_t due) {
    snprintf(out->id, sizeof out->id, "%s", id);
    snprintf(out->title, sizeof out->title, "%s", title);
    out->prio = prio;
    out->est = est;
    out->due = due;
    out->rev = 1;
    out->status = TODO;
}

bool dom_status_parse(const char *raw, TaskStatus *out) {
    for (int i = 0; i < 4; i++) {
        if (str_ieq(raw, STATUS_TEXT[i])) {
            *out = (TaskStatus)i;
            return true;
        }
    }
    return false;
}

const char *dom_status_text(TaskStatus status) {
    int index = (int)status;
    if (index < 0 || index > 3) {
        return "TODO";
    }
    return STATUS_TEXT[index];
}

int64_t dom_bonus(TaskStatus status) {
    if (status == DOING) {
        return 40;
    }
    if (status == DONE) {
        return 120;
    }
    if (status == BLOCKED) {
        return -60;
    }
    return 0;
}

int64_t dom_score(const Task *task) {
    return task->prio * 100 + task->est * 3 + dom_bonus(task->status) - task->due / 10;
}

bool dom_can_move(TaskStatus src, TaskStatus dst) {
    if (src == TODO) {
        return dst == DOING || dst == BLOCKED;
    }
    if (src == DOING) {
        return dst == DONE || dst == BLOCKED || dst == TODO;
    }
    if (src == BLOCKED) {
        return dst == TODO || dst == DOING;
    }
    if (src == DONE) {
        return dst == TODO;
    }
    return false;
}

bool dom_is_late(const Task *task, int64_t tick) {
    return task->due <= tick && task->status != DONE;
}

int64_t dom_trunc_div(int64_t total, int64_t count) {
    if (count <= 0) {
        return 0;
    }
    int64_t magnitude = total < 0 ? -total : total;
    int64_t quotient = magnitude / count;
    return total >= 0 ? quotient : -quotient;
}
