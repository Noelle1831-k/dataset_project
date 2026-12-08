#include "common.h"

bool dom_valid_atom(const char *text, size_t limit) {
    size_t index;
    size_t length;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length < 1 || length > limit) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = text[index];
        bool alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

void dom_make_task(Task *task, const char *id, const char *title,
                   int64_t priority, int64_t duration, int64_t start) {
    memset(task, 0, sizeof(*task));
    snprintf(task->id, sizeof(task->id), "%s", id);
    snprintf(task->title, sizeof(task->title), "%s", title);
    task->priority = priority;
    task->duration = duration;
    task->start = start;
    task->progress = 0;
}

int64_t dom_end(const Task *task) {
    return task->start + task->duration;
}

const char *dom_status(const Task *task) {
    if (task->progress == 0) {
        return "PENDING";
    }
    if (task->progress >= MAX_PROGRESS) {
        return "DONE";
    }
    return "ACTIVE";
}

int64_t dom_score(const Task *task) {
    return task->priority * 10000 + task->progress * 100 +
           (MAX_MINUTE - dom_end(task));
}

bool dom_overlap(const Task *left, const Task *right) {
    return left->start < dom_end(right) && right->start < dom_end(left);
}

StatusCode dom_validate(const Task *task) {
    if (task->priority < MIN_PRIORITY || task->priority > MAX_PRIORITY) {
        return ST_BAD_RANGE;
    }
    if (task->duration < MIN_DURATION || task->duration > MAX_DURATION) {
        return ST_BAD_RANGE;
    }
    if (task->start < MIN_START || task->start > MAX_MINUTE) {
        return ST_BAD_RANGE;
    }
    if (task->progress < MIN_PROGRESS || task->progress > MAX_PROGRESS) {
        return ST_BAD_RANGE;
    }
    if (dom_end(task) > MAX_MINUTE) {
        return ST_BAD_RANGE;
    }
    return ST_OK;
}
