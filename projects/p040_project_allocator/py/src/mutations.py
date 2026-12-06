"""State transitions for members, tasks, assignments and execution."""

from store import Member, Task, STATUS_ACTIVE, STATUS_DONE, STATUS_PENDING


def add_member(store, ident, skill, rate):
    if ident in store.members:
        return "DUP"
    store.add_member(Member(ident, skill, rate))
    return None


def add_task(store, ident, skill, duration, priority, dep):
    if ident in store.tasks:
        return "DUP"
    if dep != "-" and dep not in store.tasks:
        return "NOTFOUND"
    store.add_task(Task(ident, skill, duration, priority, None if dep == "-" else dep))
    return None


def assign(store, task_id, member_id):
    task = store.tasks.get(task_id)
    member = store.members.get(member_id)
    if task is None or member is None:
        return "NOTFOUND"
    if task.status != STATUS_PENDING:
        return "STATE"
    if task.member is not None:
        return "STATE"
    if member.busy:
        return "BUSY"
    if member.skill != task.skill:
        return "SKILL"
    task.member = member_id
    member.busy = True
    member.task = task_id
    return None


def start(store, task_id):
    task = store.tasks.get(task_id)
    if task is None:
        return "NOTFOUND"
    if task.status != STATUS_PENDING or task.member is None:
        return "STATE"
    member = store.members.get(task.member)
    if member is None:
        return "NOTFOUND"
    if not store.dep_done(task):
        return "DEP"
    cost = member.rate * task.duration
    if cost > store.remaining():
        return "BUDGET"
    task.status = STATUS_ACTIVE
    task.cost = cost
    store.spent += cost
    store.day += task.duration
    return None


def complete(store, task_id):
    task = store.tasks.get(task_id)
    if task is None:
        return "NOTFOUND"
    if task.status != STATUS_ACTIVE:
        return "STATE"
    member = store.members.get(task.member)
    if member is None:
        return "NOTFOUND"
    task.status = STATUS_DONE
    member.busy = False
    member.task = None
    member.completed += 1
    return None


def member_free(store, member_id):
    member = store.members.get(member_id)
    if member is None:
        return False
    return not member.busy
