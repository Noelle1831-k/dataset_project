from parser import parse_int


def rank_key(task):
    return (-task.priority, task.progress, task.deadline, task.duration, task.task_id)


def ranked_tasks(store):
    candidates = []
    for task in store.ordered():
        if task.progress < 100:
            candidates.append(task)
    candidates.sort(key=rank_key)
    return candidates


def rank_command(store, parts):
    if len(parts) != 2:
        return "ERR ARGS"
    try:
        limit = parse_int(parts[1])
    except ValueError:
        return "ERR NUM"
    if limit < 1 or limit > 100:
        return "ERR DOMAIN"
    candidates = ranked_tasks(store)
    if limit < len(candidates):
        candidates = candidates[:limit]
    lines = ["RANK " + str(len(candidates))]
    position = 1
    for task in candidates:
        lines.append("RANKED " + str(position) + " " + task.task_id + " " +
                     str(task.priority) + " " + str(task.progress) + " " +
                     str(task.deadline) + " " + task.status())
        position += 1
    return "\n".join(lines)


def schedule_command(store, parts):
    if len(parts) != 2:
        return "ERR ARGS"
    try:
        capacity = parse_int(parts[1])
    except ValueError:
        return "ERR NUM"
    if capacity < 1 or capacity > 100000:
        return "ERR DOMAIN"
    used = 0
    late = 0
    slots = []
    for task in ranked_tasks(store):
        if used + task.duration > capacity:
            continue
        start = used
        end = start + task.duration
        if end > task.deadline:
            late += 1
        slots.append((task, start, end))
        used = end
    lines = ["SCHEDULE " + str(len(slots)) + " " + str(used) + " " + str(late)]
    position = 1
    for task, start, end in slots:
        lines.append("SLOT " + str(position) + " " + task.task_id + " " +
                     str(start) + " " + str(end) + " " + str(task.deadline))
        position += 1
    return "\n".join(lines)
