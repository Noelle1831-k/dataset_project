from parser import valid_id, valid_title, parse_int
from store import Task


def _numbers(parts):
    values = []
    for index in range(2, len(parts)):
        values.append(parse_int(parts[index]))
    return values


def add_task(store, history, parts):
    if len(parts) != 6:
        return "ERR ARGS"
    task_id = parts[1]
    title = parts[2]
    if not valid_id(task_id) or not valid_title(title):
        return "ERR NUM"
    try:
        priority = parse_int(parts[3])
        duration = parse_int(parts[4])
        deadline = parse_int(parts[5])
    except ValueError:
        return "ERR NUM"
    if priority < 1 or priority > 5:
        return "ERR DOMAIN"
    if duration < 1 or duration > 480:
        return "ERR DOMAIN"
    if deadline < 0 or deadline > 1000000:
        return "ERR DOMAIN"
    if store.exists(task_id):
        return "ERR EXISTS"
    task = Task(task_id, title, priority, duration, deadline, 0)
    store.insert(task)
    history.record("ADD", None, task_id)
    return "OK ADD " + task_id


def update_task(store, history, parts):
    if len(parts) != 5:
        return "ERR ARGS"
    task_id = parts[1]
    if not valid_id(task_id):
        return "ERR NUM"
    try:
        priority = parse_int(parts[2])
        duration = parse_int(parts[3])
        deadline = parse_int(parts[4])
    except ValueError:
        return "ERR NUM"
    if priority < 1 or priority > 5:
        return "ERR DOMAIN"
    if duration < 1 or duration > 480:
        return "ERR DOMAIN"
    if deadline < 0 or deadline > 1000000:
        return "ERR DOMAIN"
    task = store.get(task_id)
    if task is None:
        return "ERR NOT_FOUND"
    before = task.clone()
    task.priority = priority
    task.duration = duration
    task.deadline = deadline
    history.record("UPDATE", before, task_id)
    return "OK UPDATE " + task_id


def delete_task(store, history, parts):
    if len(parts) != 2:
        return "ERR ARGS"
    task_id = parts[1]
    if not valid_id(task_id):
        return "ERR NUM"
    task = store.get(task_id)
    if task is None:
        return "ERR NOT_FOUND"
    before = task.clone()
    store.remove(task_id)
    history.record("DEL", before, task_id)
    return "OK DEL " + task_id


def set_progress(store, history, parts):
    if len(parts) != 3:
        return "ERR ARGS"
    task_id = parts[1]
    if not valid_id(task_id):
        return "ERR NUM"
    try:
        percent = parse_int(parts[2])
    except ValueError:
        return "ERR NUM"
    if percent < 0 or percent > 100:
        return "ERR DOMAIN"
    task = store.get(task_id)
    if task is None:
        return "ERR NOT_FOUND"
    before = task.clone()
    task.progress = percent
    history.record("PROGRESS", before, task_id)
    status = task.status()
    return "OK PROGRESS " + task_id + " " + str(percent) + " " + status
