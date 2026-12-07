"""Task container, id lookup and project registry."""

TASK_CAP = 8192
PROJECT_CAP = 2048

tasks = []
projects = []


def reset():
    del tasks[:]
    del projects[:]


def new_task(tid, project, pri, est, assignee):
    return {
        "id": tid,
        "project": project,
        "pri": pri,
        "est": est,
        "act": 0,
        "status": "TODO",
        "assignee": assignee,
        "revs": 0,
    }


def find_index(tid):
    idx = 0
    while idx < len(tasks):
        if tasks[idx]["id"] == tid:
            return idx
        idx += 1
    return -1


def find(tid):
    idx = find_index(tid)
    if idx < 0:
        return None
    return tasks[idx]


def project_exists(name):
    idx = 0
    while idx < len(projects):
        if projects[idx] == name:
            return True
        idx += 1
    return False


def touch_project(name):
    if not project_exists(name) and len(projects) < PROJECT_CAP:
        projects.append(name)


def insert_task(rec):
    if len(tasks) >= TASK_CAP:
        return False
    tasks.append(rec)
    touch_project(rec["project"])
    return True


def restore_task(rec):
    if len(tasks) >= TASK_CAP:
        return False
    if find_index(rec["id"]) >= 0:
        return False
    tasks.append(dict(rec))
    touch_project(rec["project"])
    return True


def replace_at(idx, rec):
    if idx < 0 or idx >= len(tasks):
        return False
    tasks[idx] = dict(rec)
    return True


def remove_at(idx):
    if idx < 0 or idx >= len(tasks):
        return False
    del tasks[idx]
    return True


def remove_by_id(tid):
    return remove_at(find_index(tid))


def total_tasks():
    return len(tasks)


def project_total(name):
    count = 0
    idx = 0
    while idx < len(tasks):
        if tasks[idx]["project"] == name:
            count += 1
        idx += 1
    return count
