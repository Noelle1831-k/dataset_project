"""Status and progress-range filtering with deterministic ordering."""

from parser import parse_int, is_status


def query_key(task):
    return (-task.priority, -task.progress, task.tid)


def in_window(progress, lo, hi):
    return lo <= progress <= hi


def collect_matches(store, status, lo, hi):
    matches = []
    for task in store.tasks.values():
        if task.status() == status and in_window(task.progress, lo, hi):
            matches.append(task)
    matches.sort(key=query_key)
    return matches


def do_query(store, args, emit):
    if len(args) != 3:
        emit("ERR ARGS")
        return
    lo = parse_int(args[1])
    hi = parse_int(args[2])
    if lo is None or hi is None:
        emit("ERR BAD_INT")
        return
    status = args[0]
    if not is_status(status):
        emit("ERR STATUS")
        return
    matches = collect_matches(store, status, lo, hi)
    emit("QUERY {}".format(len(matches)))
    for task in matches:
        emit("Q {} {} {} {}".format(task.tid, task.priority, task.progress, task.title))
