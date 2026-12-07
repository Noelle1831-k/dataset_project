#include "app.h"

static const char *check_metrics(const char **args, int argc, long long *dur, long long *prio, long long *deadline) {
    if (argc != 4) {
        return "BAD_ARGS";
    }
    if (!parse_int(args[1], dur)) {
        return "BAD_ARGS";
    }
    if (!parse_int(args[2], prio)) {
        return "BAD_ARGS";
    }
    if (!parse_int(args[3], deadline)) {
        return "BAD_ARGS";
    }
    if (!in_range(*dur, 1, 10000)) {
        return "BAD_ARGS";
    }
    if (!in_range(*prio, 1, 5)) {
        return "BAD_ARGS";
    }
    if (!in_range(*deadline, 0, 1000000)) {
        return "BAD_ARGS";
    }
    return NULL;
}

const char *do_add(Store *state, const char **args, int argc) {
    long long dur = 0;
    long long prio = 0;
    long long deadline = 0;
    Snapshot snap;
    const char *err = check_metrics(args, argc, &dur, &prio, &deadline);
    if (err != NULL) {
        return err;
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    if (find_index(state, args[0]) >= 0) {
        return "DUP_ID";
    }
    if (state->count >= MAX_TASKS) {
        return "FULL";
    }
    snapshot_store(state, &snap);
    push_history(state, &snap);
    append_task(state, make_task(args[0], dur, prio, deadline));
    return NULL;
}

const char *do_upd(Store *state, const char **args, int argc) {
    long long dur = 0;
    long long prio = 0;
    long long deadline = 0;
    Snapshot snap;
    int index = 0;
    Task *task = NULL;
    const char *err = check_metrics(args, argc, &dur, &prio, &deadline);
    if (err != NULL) {
        return err;
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    snapshot_store(state, &snap);
    push_history(state, &snap);
    task = at(state, index);
    task->dur = dur;
    task->prio = prio;
    task->deadline = deadline;
    task->status = STATUS_PENDING;
    task->start = -1;
    task->end = -1;
    task->progress = 0;
    return NULL;
}

const char *do_del(Store *state, const char **args, int argc) {
    Snapshot snap;
    int index = 0;
    if (argc != 1) {
        return "BAD_ARGS";
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    snapshot_store(state, &snap);
    push_history(state, &snap);
    remove_at(state, index);
    return NULL;
}

bool overlaps_interval(const Store *state, int skip, long long start, long long end) {
    int index = 0;
    while (index < state->count) {
        if (index != skip) {
            const Task *task = &state->tasks[index];
            if (task->status == STATUS_PLANNED) {
                if (start < task->end && task->start < end) {
                    return true;
                }
            }
        }
        index += 1;
    }
    return false;
}

const char *do_plan(Store *state, const char **args, int argc) {
    long long start = 0;
    long long end = 0;
    int index = 0;
    Task *task = NULL;
    Snapshot snap;
    if (argc != 2) {
        return "BAD_ARGS";
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    if (!parse_int(args[1], &start)) {
        return "BAD_ARGS";
    }
    if (!in_range(start, 0, 1000000)) {
        return "BAD_ARGS";
    }
    index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    task = at(state, index);
    if (task->status == STATUS_DONE) {
        return "STATE";
    }
    end = start + task->dur;
    if (overlaps_interval(state, index, start, end)) {
        return "CONFLICT";
    }
    snapshot_store(state, &snap);
    push_history(state, &snap);
    task->status = STATUS_PLANNED;
    task->start = start;
    task->end = end;
    task->progress = 0;
    return NULL;
}

const char *do_done(Store *state, const char **args, int argc) {
    int index = 0;
    Task *task = NULL;
    Snapshot snap;
    if (argc != 1) {
        return "BAD_ARGS";
    }
    if (!valid_id(args[0])) {
        return "BAD_ARGS";
    }
    index = find_index(state, args[0]);
    if (index < 0) {
        return "NO_ID";
    }
    task = at(state, index);
    if (task->status != STATUS_PLANNED) {
        return "STATE";
    }
    snapshot_store(state, &snap);
    push_history(state, &snap);
    task->status = STATUS_DONE;
    task->progress = 100;
    return NULL;
}
