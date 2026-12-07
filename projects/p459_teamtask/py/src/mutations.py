try:
    from . import history, parser
    from .store import find_member, find_task
except ImportError:
    import history
    import parser
    from store import find_member, find_task


def cmd_member(store, args):
    if len(args) != 3:
        return "ERR ARG"
    mid = args[0]
    name = args[1]
    capacity = parser.parse_int(args[2])
    if not parser.valid_id(mid) or not parser.valid_id(name):
        return "ERR ARG"
    if capacity is None:
        return "ERR ARG"
    if not parser.in_range(capacity, 0, 100000):
        return "ERR RANGE"
    if find_member(store, mid) is not None:
        return "ERR EXISTS"
    store["members"][mid] = {"id": mid, "name": name, "capacity": capacity}
    history.record(store, "MEMBER_ADD", mid)
    return "OK MEMBER " + mid


def cmd_task(store, args):
    if len(args) < 6:
        return "ERR ARG"
    tid = args[0]
    assignee = args[1]
    priority = parser.parse_int(args[2])
    deadline = parser.parse_int(args[3])
    estimate = parser.parse_int(args[4])
    title = parser.join_title(args, 5)
    if not parser.valid_id(tid) or not parser.valid_id(assignee):
        return "ERR ARG"
    if len(title) > 120:
        return "ERR ARG"
    if priority is None or deadline is None or estimate is None:
        return "ERR ARG"
    if not parser.in_range(priority, 1, 5):
        return "ERR RANGE"
    if not parser.in_range(deadline, 0, 100000):
        return "ERR RANGE"
    if not parser.in_range(estimate, 1, 100000):
        return "ERR RANGE"
    if find_task(store, tid) is not None:
        return "ERR EXISTS"
    if find_member(store, assignee) is None:
        return "ERR NOTFOUND"
    store["tasks"][tid] = {
        "id": tid,
        "title": title,
        "assignee": assignee,
        "priority": priority,
        "deadline": deadline,
        "estimate": estimate,
        "logged": 0,
        "status": "TODO",
    }
    history.record(store, "TASK_ADD", tid)
    return "OK TASK " + tid


def cmd_assign(store, args):
    if len(args) != 2:
        return "ERR ARG"
    tid = args[0]
    mid = args[1]
    task = find_task(store, tid)
    if task is None:
        return "ERR NOTFOUND"
    if find_member(store, mid) is None:
        return "ERR NOTFOUND"
    if task["assignee"] == mid:
        return "ERR STATE"
    history.record(store, "ASSIGN", tid, task)
    task["assignee"] = mid
    return "OK ASSIGN " + tid


def cmd_log(store, args):
    if len(args) != 2:
        return "ERR ARG"
    tid = args[0]
    minutes = parser.parse_int(args[1])
    task = find_task(store, tid)
    if task is None:
        return "ERR NOTFOUND"
    if minutes is None:
        return "ERR ARG"
    if not parser.in_range(minutes, 1, 100000):
        return "ERR RANGE"
    if task["status"] == "DONE":
        return "ERR STATE"
    if task["logged"] + minutes > 1000000:
        return "ERR RANGE"
    history.record(store, "LOG", tid, task)
    task["logged"] = task["logged"] + minutes
    return "OK LOG " + tid


def cmd_status(store, args):
    if len(args) != 2:
        return "ERR ARG"
    tid = args[0]
    status = parser.parse_status(args[1])
    task = find_task(store, tid)
    if status is None:
        return "ERR ARG"
    if task is None:
        return "ERR NOTFOUND"
    if task["status"] == status:
        return "ERR STATE"
    history.record(store, "STATUS", tid, task)
    task["status"] = status
    return "OK STATUS " + tid


def cmd_del(store, args):
    if len(args) != 1:
        return "ERR ARG"
    tid = args[0]
    task = find_task(store, tid)
    if task is None:
        return "ERR NOTFOUND"
    history.record(store, "TASK_DEL", tid, task)
    del store["tasks"][tid]
    return "OK DEL " + tid
