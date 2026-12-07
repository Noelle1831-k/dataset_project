#include "common.h"

static void normalize_status(Project *project, bool progress_given,
                             int64_t new_progress, const char *new_status) {
    if (new_status == NULL) {
        if (progress_given && new_progress < MAX_PROGRESS &&
            strcmp(project->status, "DONE") == 0) {
            snprintf(project->status, sizeof(project->status), "OPEN");
        }
    }
    if (progress_given) {
        project->progress = new_progress;
    }
    if (new_status != NULL) {
        snprintf(project->status, sizeof(project->status), "%s", new_status);
        if (strcmp(new_status, "DONE") == 0) {
            project->progress = MAX_PROGRESS;
        }
    }
    if (project->progress == MAX_PROGRESS) {
        snprintf(project->status, sizeof(project->status), "DONE");
    } else if (strcmp(project->status, "DONE") == 0) {
        project->progress = MAX_PROGRESS;
    }
}

const char *ops_register(Registry *reg, Journal *journal, const Args *args, OutBuf *out) {
    static const char *const required[] = {"id", "owner", "title", "budget", "due"};
    const char *error = require_keys(args, required, 5, NULL, 0);
    if (error != NULL) {
        return error;
    }
    char pid[MAX_WORD_LEN + 1];
    char owner[MAX_WORD_LEN + 1];
    char title[MAX_WORD_LEN + 1];
    int64_t budget = 0;
    int64_t due = 0;
    if (!parse_word(args_get(args, "id"), 32, pid, sizeof(pid))) {
        return "BAD_ID";
    }
    if (!parse_word(args_get(args, "owner"), 32, owner, sizeof(owner))) {
        return "BAD_OWNER";
    }
    if (!parse_word(args_get(args, "title"), 32, title, sizeof(title))) {
        return "BAD_TITLE";
    }
    if (!parse_int(args_get(args, "budget"), 0, MAX_BUDGET, &budget)) {
        return "BAD_BUDGET";
    }
    if (!parse_int(args_get(args, "due"), 0, MAX_DUE, &due)) {
        return "BAD_DUE";
    }
    if (reg_contains(reg, pid)) {
        return "DUPLICATE";
    }
    int snapshot_count = 0;
    Project *snapshot = reg_clone_all(reg, &snapshot_count);
    jrn_record(journal, "REGISTER", pid, snapshot, snapshot_count);
    Project project = dom_build(pid, title, owner, budget, due);
    reg_add(reg, &project);
    char line[128];
    snprintf(line, sizeof(line), "OK REGISTER id=%s count=%d", pid, reg_count(reg));
    out_line(out, line);
    return NULL;
}

const char *ops_update(Registry *reg, Journal *journal, const Args *args, OutBuf *out) {
    static const char *const required[] = {"id"};
    static const char *const optional[] = {"progress", "status", "tasks"};
    const char *error = require_keys(args, required, 1, optional, 3);
    if (error != NULL) {
        return error;
    }
    char pid[MAX_WORD_LEN + 1];
    if (!parse_word(args_get(args, "id"), 32, pid, sizeof(pid))) {
        return "BAD_ID";
    }
    Project *project = reg_get(reg, pid);
    if (project == NULL) {
        return "NOT_FOUND";
    }
    bool progress_given = args_has(args, "progress");
    bool status_given = args_has(args, "status");
    bool tasks_given = args_has(args, "tasks");
    if (!progress_given && !status_given && !tasks_given) {
        return "ARG_MISSING";
    }
    int64_t new_progress = 0;
    if (progress_given && !parse_int(args_get(args, "progress"), 0, MAX_PROGRESS, &new_progress)) {
        return "BAD_PROGRESS";
    }
    const char *new_status = status_given ? args_get(args, "status") : NULL;
    if (new_status != NULL && !dom_status_valid(new_status)) {
        return "BAD_STATUS";
    }
    int64_t new_tasks = 0;
    if (tasks_given && !parse_int(args_get(args, "tasks"), 0, MAX_TASKS, &new_tasks)) {
        return "BAD_TASKS";
    }
    int snapshot_count = 0;
    Project *snapshot = reg_clone_all(reg, &snapshot_count);
    jrn_record(journal, "UPDATE", pid, snapshot, snapshot_count);
    normalize_status(project, progress_given, new_progress, new_status);
    if (tasks_given) {
        project->tasks = new_tasks;
    }
    char line[160];
    snprintf(line, sizeof(line), "OK UPDATE id=%s status=%s progress=%" PRId64
             " tasks=%" PRId64, project->pid, project->status, project->progress,
             project->tasks);
    out_line(out, line);
    return NULL;
}

const char *ops_remove(Registry *reg, Journal *journal, const Args *args, OutBuf *out) {
    static const char *const required[] = {"id"};
    const char *error = require_keys(args, required, 1, NULL, 0);
    if (error != NULL) {
        return error;
    }
    char pid[MAX_WORD_LEN + 1];
    if (!parse_word(args_get(args, "id"), 32, pid, sizeof(pid))) {
        return "BAD_ID";
    }
    if (!reg_contains(reg, pid)) {
        return "NOT_FOUND";
    }
    int snapshot_count = 0;
    Project *snapshot = reg_clone_all(reg, &snapshot_count);
    jrn_record(journal, "REMOVE", pid, snapshot, snapshot_count);
    reg_remove(reg, pid);
    char line[128];
    snprintf(line, sizeof(line), "OK REMOVE id=%s count=%d", pid, reg_count(reg));
    out_line(out, line);
    return NULL;
}

const char *ops_rollback(Registry *reg, Journal *journal, const Args *args, OutBuf *out) {
    static const char *const required[] = {"n"};
    const char *error = require_keys(args, required, 1, NULL, 0);
    if (error != NULL) {
        return error;
    }
    int64_t count = 0;
    if (!parse_int(args_get(args, "n"), 0, 1000000, &count)) {
        return "BAD_N";
    }
    Project *state = NULL;
    int state_count = 0;
    StatusCode status = jrn_rollback(journal, (int)count, &state, &state_count);
    if (status != ST_OK) {
        return "ROLLBACK_RANGE";
    }
    reg_restore(reg, state, state_count);
    free(state);
    char line[128];
    snprintf(line, sizeof(line), "OK ROLLBACK n=%" PRId64 " count=%d", count, reg_count(reg));
    out_line(out, line);
    return NULL;
}
