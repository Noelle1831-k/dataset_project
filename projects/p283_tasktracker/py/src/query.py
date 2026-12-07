from parser import parse_int

SCOPES = ("ALL", "PENDING", "ACTIVE", "DONE")


def _matches(task, scope, minimum):
    if task.priority < minimum:
        return False
    if scope == "ALL":
        return True
    return task.status() == scope


def list_tasks(store, parts):
    if len(parts) != 2 and len(parts) != 3:
        return "ERR ARGS"
    scope = parts[1]
    if scope not in SCOPES:
        return "ERR DOMAIN"
    minimum = 1
    if len(parts) == 3:
        try:
            minimum = parse_int(parts[2])
        except ValueError:
            return "ERR NUM"
        if minimum < 1 or minimum > 5:
            return "ERR DOMAIN"
    chosen = []
    for task in store.ordered():
        if _matches(task, scope, minimum):
            chosen.append(task)
    lines = ["LIST " + str(len(chosen))]
    for task in chosen:
        lines.append("TASK " + task.task_id + " " + task.title + " " +
                     str(task.priority) + " " + str(task.duration) + " " +
                     str(task.deadline) + " " + str(task.progress) + " " +
                     task.status())
    return "\n".join(lines)
