#include "app.h"

int average_progress(const State *state) {
    int count = state_live_count(state);
    if (count == 0) {
        return 0;
    }
    return progress_total(state) / count;
}

void stats_line(const State *state, char *buffer, size_t cap) {
    int active = 0;
    int done = 0;
    int late = 0;
    status_counts(state, &active, &done, &late);
    snprintf(buffer, cap,
             "STATS projects=%d active=%d done=%d late=%d avg_progress=%d "
             "total_spent=%d budget_left=%d",
             state_live_count(state), active, done, late,
             average_progress(state), spent_total(state), budget_left(state));
}

void project_line(const Project *project, char *buffer, size_t cap) {
    snprintf(buffer, cap,
             "STATE %s cost=%d deadline=%d priority=%d units=%d progress=%d spent=%d status=%s",
             project->id, project->cost, project->deadline, project->priority,
             project->units, project->progress, project->spent,
             status_name(project->status));
}
