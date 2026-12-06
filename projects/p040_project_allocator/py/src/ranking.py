"""Deterministic multi-key ranking and top-K selection."""

from store import STATUS_DONE


def rank_tasks(store, limit):
    picks = []
    for ident in store.task_order:
        task = store.tasks[ident]
        if task.status == STATUS_DONE:
            continue
        picks.append(task)
    picks.sort(key=lambda task: (-task.priority, task.duration, task.ident))
    if limit < len(picks):
        picks = picks[:limit]
    lines = ["RANK TASKS {}".format(len(picks))]
    for task in picks:
        lines.append("{} {} {}".format(task.ident, task.priority, task.duration))
    return None, lines


def rank_members(store, limit):
    picks = []
    for ident in store.member_order:
        picks.append(store.members[ident])
    picks.sort(key=lambda member: (-member.completed, member.rate, member.ident))
    if limit < len(picks):
        picks = picks[:limit]
    lines = ["RANK MEMBERS {}".format(len(picks))]
    for member in picks:
        lines.append("{} {} {}".format(member.ident, member.completed, member.rate))
    return None, lines


def dispatch(store, args):
    if len(args) != 2:
        return "SYNTAX", []
    limit = args[1]
    if limit < 0:
        return "ARG", []
    if args[0] == "TASKS":
        return rank_tasks(store, limit)
    if args[0] == "MEMBERS":
        return rank_members(store, limit)
    return "SYNTAX", []
