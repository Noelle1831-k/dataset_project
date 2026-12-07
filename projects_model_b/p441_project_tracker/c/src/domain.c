#include "common.h"

Project dom_build(const char *pid, const char *title, const char *owner,
                  int64_t budget, int64_t due) {
    Project project;
    memset(&project, 0, sizeof(project));
    snprintf(project.pid, sizeof(project.pid), "%s", pid);
    snprintf(project.title, sizeof(project.title), "%s", title);
    snprintf(project.owner, sizeof(project.owner), "%s", owner);
    snprintf(project.status, sizeof(project.status), "OPEN");
    project.progress = 0;
    project.budget = budget;
    project.due = due;
    project.tasks = 0;
    return project;
}

int64_t dom_risk(const Project *project) {
    int64_t remaining = MAX_PROGRESS - project->progress;
    return (remaining * project->budget) / 1000;
}

void dom_render(const Project *project, char *buffer, size_t capacity) {
    snprintf(buffer, capacity,
             "PROJECT id=%s owner=%s status=%s progress=%" PRId64
             " budget=%" PRId64 " due=%" PRId64 " tasks=%" PRId64 " risk=%" PRId64,
             project->pid, project->owner, project->status, project->progress,
             project->budget, project->due, project->tasks, dom_risk(project));
}

bool dom_status_valid(const char *value) {
    return strcmp(value, "OPEN") == 0 || strcmp(value, "HOLD") == 0 ||
           strcmp(value, "DONE") == 0;
}

bool dom_stalled(const Project *project) {
    return strcmp(project->status, "OPEN") == 0 && project->progress < STALL_LIMIT;
}
