"""Read-only queries: task/member lookup, listings and ready scans."""

from store import STATUS_DONE, STATUS_PENDING


def format_task(task):
    dep = task.dep if task.dep is not None else "-"
    member = task.member if task.member is not None else "-"
    return "TASK {} {} {} {} {} {} {}".format(
        task.ident, task.status, task.skill, task.duration,
        task.priority, dep, member)


def format_member(member):
    task = member.task if member.task is not None else "-"
    state = "BUSY" if member.busy else "IDLE"
    return "MEMBER {} {} {} {} {} {}".format(
        member.ident, member.skill, member.rate, state, task, member.completed)


def task_detail(store, ident):
    task = store.tasks.get(ident)
    if task is None:
        return "NOTFOUND", []
    return None, [format_task(task)]


def member_detail(store, ident):
    member = store.members.get(ident)
    if member is None:
        return "NOTFOUND", []
    return None, [format_member(member)]


def list_tasks(store):
    lines = ["LIST {}".format(len(store.task_order))]
    for ident in store.task_order:
        lines.append(format_task(store.tasks[ident]))
    return None, lines


def ready_tasks(store):
    ids = []
    for ident in store.task_order:
        task = store.tasks[ident]
        if task.status != STATUS_PENDING:
            continue
        if task.member is not None:
            continue
        if not store.dep_done(task):
            continue
        ids.append(ident)
    head = "READY {}".format(len(ids))
    if len(ids) > 0:
        return None, [head + " " + " ".join(ids)]
    return None, [head]


def budget_view(store):
    return None, ["BUDGET {} {}".format(store.remaining(), store.spent)]


def dispatch(store, args):
    if len(args) == 0:
        return "SYNTAX", []
    mode = args[0]
    if mode == "TASK":
        if len(args) != 2:
            return "SYNTAX", []
        return task_detail(store, args[1])
    if mode == "MEMBER":
        if len(args) != 2:
            return "SYNTAX", []
        return member_detail(store, args[1])
    if mode == "LIST":
        if len(args) != 1:
            return "SYNTAX", []
        return list_tasks(store)
    if mode == "READY":
        if len(args) != 1:
            return "SYNTAX", []
        return ready_tasks(store)
    if mode == "BUDGET":
        if len(args) != 1:
            return "SYNTAX", []
        return budget_view(store)
    return "SYNTAX", []


def done_count(store):
    total = 0
    for ident in store.task_order:
        if store.tasks[ident].status == STATUS_DONE:
            total += 1
    return total
