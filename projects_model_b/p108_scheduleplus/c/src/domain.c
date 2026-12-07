#include "common.h"

FlowMode dom_flow(const Task *task)
{
    if (task->progress >= 100) {
        return FLOW_DONE;
    }
    if (task->progress > 0) {
        return FLOW_ACTIVE;
    }
    return FLOW_PENDING;
}

const char *dom_flow_name(FlowMode flow)
{
    if (flow == FLOW_DONE) {
        return "done";
    }
    if (flow == FLOW_ACTIVE) {
        return "active";
    }
    return "pending";
}

StatusCode dom_build(Task *task, const char *id, const char *title, int dur, int pri, int start,
                     const char *tag)
{
    if (dur < 1 || dur > 600) {
        return ST_BAD_ARG;
    }
    if (pri < 0 || pri > 100) {
        return ST_BAD_ARG;
    }
    if (start < 0 || start > 10080) {
        return ST_BAD_ARG;
    }
    memset(task, 0, sizeof(*task));
    snprintf(task->id, ID_CAP, "%s", id);
    snprintf(task->title, TITLE_CAP, "%s", title);
    snprintf(task->tag, TAG_CAP, "%s", tag);
    task->dur = dur;
    task->pri = pri;
    task->start = start;
    task->progress = 0;
    return ST_OK;
}

StatusCode dom_progress(Task *task, int progress)
{
    if (progress < 0 || progress > 100) {
        return ST_BAD_ARG;
    }
    task->progress = progress;
    return ST_OK;
}

void dom_render(const Task *task, char *out, size_t size)
{
    snprintf(out, size,
             "TASK id=%s title=%s dur=%d pri=%d start=%d progress=%d tag=%s status=%s",
             task->id, task->title, task->dur, task->pri, task->start, task->progress,
             task->tag, dom_flow_name(dom_flow(task)));
}
