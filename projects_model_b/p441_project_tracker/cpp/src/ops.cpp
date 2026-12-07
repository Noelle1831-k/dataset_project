#include "common.hpp"

using namespace std;
using namespace engine;

static void normalize_status(Project &project, bool progress_given,
                             i64 new_progress, const string &new_status) {
    if (new_status.empty()) {
        if (progress_given && new_progress < MAX_PROGRESS &&
            project.status == STATUS_DONE) {
            project.status = STATUS_OPEN;
        }
    }
    if (progress_given) {
        project.progress = new_progress;
    }
    if (!new_status.empty()) {
        project.status = new_status;
        if (new_status == STATUS_DONE) {
            project.progress = MAX_PROGRESS;
        }
    }
    if (project.progress == MAX_PROGRESS) {
        project.status = STATUS_DONE;
    } else if (project.status == STATUS_DONE) {
        project.progress = MAX_PROGRESS;
    }
}

Outcome engine::apply_register(Registry &registry, JournalLog &journal,
                               const map<string, string> &args) {
    string error = require_keys(args, {"id", "owner", "title", "budget", "due"});
    if (!error.empty()) {
        return {error, {}};
    }
    string pid;
    string owner;
    string title;
    i64 budget = 0;
    i64 due = 0;
    if (!parse_word(args.at("id"), 32, pid)) {
        return {"BAD_ID", {}};
    }
    if (!parse_word(args.at("owner"), 32, owner)) {
        return {"BAD_OWNER", {}};
    }
    if (!parse_word(args.at("title"), 32, title)) {
        return {"BAD_TITLE", {}};
    }
    if (!parse_int(args.at("budget"), 0, MAX_BUDGET, budget)) {
        return {"BAD_BUDGET", {}};
    }
    if (!parse_int(args.at("due"), 0, MAX_DUE, due)) {
        return {"BAD_DUE", {}};
    }
    if (registry.contains(pid)) {
        return {"DUPLICATE", {}};
    }
    journal.record("REGISTER", pid, registry.clone_state());
    registry.add(build_project(pid, title, owner, budget, due));
    return {"", {"OK REGISTER id=" + pid + " count=" + to_string(registry.size())}};
}

Outcome engine::apply_update(Registry &registry, JournalLog &journal,
                             const map<string, string> &args) {
    string error = require_keys(args, {"id"}, {"progress", "status", "tasks"});
    if (!error.empty()) {
        return {error, {}};
    }
    string pid;
    if (!parse_word(args.at("id"), 32, pid)) {
        return {"BAD_ID", {}};
    }
    Project *project = registry.get(pid);
    if (project == nullptr) {
        return {"NOT_FOUND", {}};
    }
    bool progress_given = args.count("progress") > 0;
    bool status_given = args.count("status") > 0;
    bool tasks_given = args.count("tasks") > 0;
    if (!progress_given && !status_given && !tasks_given) {
        return {"ARG_MISSING", {}};
    }
    i64 new_progress = 0;
    if (progress_given && !parse_int(args.at("progress"), 0, MAX_PROGRESS, new_progress)) {
        return {"BAD_PROGRESS", {}};
    }
    string new_status;
    if (status_given) {
        new_status = args.at("status");
        if (!status_valid(new_status)) {
            return {"BAD_STATUS", {}};
        }
    }
    i64 new_tasks = 0;
    if (tasks_given && !parse_int(args.at("tasks"), 0, MAX_TASKS, new_tasks)) {
        return {"BAD_TASKS", {}};
    }
    journal.record("UPDATE", pid, registry.clone_state());
    normalize_status(*project, progress_given, new_progress, new_status);
    if (tasks_given) {
        project->tasks = new_tasks;
    }
    return {"", {"OK UPDATE id=" + project->pid + " status=" + project->status +
                     " progress=" + to_string(project->progress) +
                     " tasks=" + to_string(project->tasks)}};
}

Outcome engine::apply_remove(Registry &registry, JournalLog &journal,
                             const map<string, string> &args) {
    string error = require_keys(args, {"id"});
    if (!error.empty()) {
        return {error, {}};
    }
    string pid;
    if (!parse_word(args.at("id"), 32, pid)) {
        return {"BAD_ID", {}};
    }
    if (!registry.contains(pid)) {
        return {"NOT_FOUND", {}};
    }
    journal.record("REMOVE", pid, registry.clone_state());
    registry.remove(pid);
    return {"", {"OK REMOVE id=" + pid + " count=" + to_string(registry.size())}};
}

Outcome engine::apply_rollback(Registry &registry, JournalLog &journal,
                               const map<string, string> &args) {
    string error = require_keys(args, {"n"});
    if (!error.empty()) {
        return {error, {}};
    }
    i64 count = 0;
    if (!parse_int(args.at("n"), 0, 1000000, count)) {
        return {"BAD_N", {}};
    }
    vector<Project> state;
    Status status = journal.rollback(static_cast<int>(count), state);
    if (status != Status::Ok) {
        return {"ROLLBACK_RANGE", {}};
    }
    registry.restore(state);
    return {"", {"OK ROLLBACK n=" + to_string(count) +
                     " count=" + to_string(registry.size())}};
}
