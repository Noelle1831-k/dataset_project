#include "common.h"

static bool domain_alnum(char value)
{
    return (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z') ||
           (value >= '0' && value <= '9');
}

bool dom_identifier_ok(const char *text)
{
    size_t index;
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char value = text[index];
        if (!domain_alnum(value) && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

bool dom_name_ok(const char *text)
{
    size_t index;
    size_t length = strlen(text);
    if (length < 1 || length > 32) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char value = text[index];
        if (!domain_alnum(value) && value != '_' && value != '-' && value != '.' &&
            value != ':' && value != '+') {
            return false;
        }
    }
    return true;
}

bool dom_make_task(const char *id, const char *name, int64_t duration,
                   int64_t priority, int64_t deadline, Task *out)
{
    if (!dom_identifier_ok(id) || !dom_name_ok(name)) {
        return false;
    }
    if (duration < 1 || duration > 100000 || priority < 0 || priority > 100) {
        return false;
    }
    if (deadline < 0 || deadline > 1000000) {
        return false;
    }
    memset(out, 0, sizeof(*out));
    strcpy(out->id, id);
    strcpy(out->name, name);
    out->duration = duration;
    out->priority = priority;
    out->deadline = deadline;
    return true;
}

void dom_render_task(const Task *task, char *buffer, size_t capacity)
{
    snprintf(buffer, capacity,
             "id=%s name=%s duration=%" PRId64 " priority=%" PRId64
             " deadline=%" PRId64,
             task->id, task->name, task->duration, task->priority,
             task->deadline);
}

void lines_init(Lines *lines)
{
    lines->items = NULL;
    lines->count = 0;
    lines->capacity = 0;
}

bool lines_add(Lines *lines, const char *text)
{
    char *copy;
    if (lines->count == lines->capacity) {
        int next = lines->capacity == 0 ? 8 : lines->capacity * 2;
        char **grown = (char **)realloc(lines->items, sizeof(char *) * (size_t)next);
        if (grown == NULL) {
            return false;
        }
        lines->items = grown;
        lines->capacity = next;
    }
    copy = (char *)malloc(strlen(text) + 1);
    if (copy == NULL) {
        return false;
    }
    strcpy(copy, text);
    lines->items[lines->count++] = copy;
    return true;
}

void lines_free(Lines *lines)
{
    int index;
    for (index = 0; index < lines->count; ++index) {
        free(lines->items[index]);
    }
    free(lines->items);
    lines_init(lines);
}
