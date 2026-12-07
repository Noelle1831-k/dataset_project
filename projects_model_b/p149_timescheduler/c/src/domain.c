#include "common.h"

static bool buf_reserve(Buf *buf, size_t needed) {
    char *replacement = NULL;
    size_t capacity = buf->capacity == 0 ? 64 : buf->capacity;
    if (needed <= buf->capacity) {
        return true;
    }
    while (capacity < needed) {
        if (capacity > (SIZE_MAX / 2)) {
            return false;
        }
        capacity *= 2;
    }
    replacement = (char *)realloc(buf->data, capacity);
    if (replacement == NULL) {
        return false;
    }
    buf->data = replacement;
    buf->capacity = capacity;
    return true;
}

void buf_init(Buf *buf) {
    buf->data = NULL;
    buf->length = 0;
    buf->capacity = 0;
}

void buf_clear(Buf *buf) {
    buf->length = 0;
    if (buf->data != NULL) {
        buf->data[0] = '\0';
    }
}

void buf_free(Buf *buf) {
    free(buf->data);
    buf->data = NULL;
    buf->length = 0;
    buf->capacity = 0;
}

bool buf_append(Buf *buf, const char *text) {
    size_t amount = strlen(text);
    if (!buf_reserve(buf, buf->length + amount + 1)) {
        return false;
    }
    memcpy(buf->data + buf->length, text, amount + 1);
    buf->length += amount;
    return true;
}

bool buf_appendf(Buf *buf, const char *format, ...) {
    va_list args;
    va_list copy;
    int amount = 0;
    va_start(args, format);
    va_copy(copy, args);
    amount = vsnprintf(NULL, 0, format, copy);
    va_end(copy);
    if (amount < 0 || !buf_reserve(buf, buf->length + (size_t)amount + 1)) {
        va_end(args);
        return false;
    }
    if (vsnprintf(buf->data + buf->length, buf->capacity - buf->length, format, args) < 0) {
        va_end(args);
        return false;
    }
    buf->length += (size_t)amount;
    va_end(args);
    return true;
}

const char *st_name(StatusCode code) {
    switch (code) {
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_RANGE:
            return "RANGE";
        case ST_FIELD:
            return "FIELD";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_CONFLICT:
            return "CONFLICT";
        case ST_STATE:
            return "STATE";
        case ST_NO_HISTORY:
            return "NO_HISTORY";
        case ST_UNKNOWN_CMD:
            return "UNKNOWN_CMD";
        case ST_INTERNAL:
            return "INTERNAL";
        default:
            return "INTERNAL";
    }
}

const char *dom_status_text(TaskStatus status) {
    if (status == STATUS_ACTIVE) {
        return "ACTIVE";
    }
    if (status == STATUS_DONE) {
        return "DONE";
    }
    return "PENDING";
}

TaskStatus dom_status_from(const char *text) {
    if (strcmp(text, "ACTIVE") == 0) {
        return STATUS_ACTIVE;
    }
    if (strcmp(text, "DONE") == 0) {
        return STATUS_DONE;
    }
    return STATUS_PENDING;
}

void dom_make_task(Task *task, const char *id, const char *title, int64_t priority, int64_t duration) {
    snprintf(task->id, ID_CAP, "%s", id);
    snprintf(task->title, ID_CAP, "%s", title);
    task->priority = priority;
    task->duration = duration;
    task->status = STATUS_PENDING;
    task->start = -1;
}

bool dom_scheduled(const Task *task) {
    return task->start >= 0;
}

int64_t dom_end(const Task *task) {
    return dom_scheduled(task) ? task->start + task->duration : -1;
}

bool dom_overlap(int64_t first_start, int64_t first_end, int64_t second_start, int64_t second_end) {
    return first_start < second_end && second_start < first_end;
}

bool dom_conflict(const Task *first, const Task *second) {
    if (!dom_scheduled(first) || !dom_scheduled(second)) {
        return false;
    }
    return dom_overlap(first->start, dom_end(first), second->start, dom_end(second));
}

void dom_render(const Task *task, Buf *out) {
    buf_appendf(out, "id=%s title=%s priority=%" PRId64 " duration=%" PRId64 " status=%s start=",
                task->id, task->title, task->priority, task->duration,
                dom_status_text(task->status));
    if (dom_scheduled(task)) {
        buf_appendf(out, "%" PRId64 "\n", task->start);
    } else {
        buf_append(out, "none\n");
    }
}
