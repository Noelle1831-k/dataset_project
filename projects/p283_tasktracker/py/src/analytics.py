def stats_command(store, parts):
    if len(parts) != 1:
        return "ERR ARGS"
    total = store.count()
    pending = 0
    active = 0
    done = 0
    total_duration = 0
    done_duration = 0
    priority_sum = 0
    priority_max = 0
    earliest = 0
    durations = []
    has_earliest = False
    for task in store.ordered():
        status = task.status()
        if status == "PENDING":
            pending += 1
        elif status == "ACTIVE":
            active += 1
        else:
            done += 1
        total_duration += task.duration
        if status == "DONE":
            done_duration += task.duration
        priority_sum += task.priority
        if task.priority > priority_max:
            priority_max = task.priority
        durations.append(task.duration)
        if status != "DONE" and (not has_earliest or task.deadline < earliest):
            earliest = task.deadline
            has_earliest = True
    average = 0 if total == 0 else priority_sum // total
    completion = 0 if total == 0 else done * 10000 // total
    durations.sort()
    median = 0 if total == 0 else durations[(total - 1) // 2]
    remaining = total_duration - done_duration
    lines = [
        "STATS " + str(total) + " " + str(pending) + " " + str(active) + " " + str(done),
        "PRIORITY " + str(priority_sum) + " " + str(average) + " " + str(priority_max),
        "DURATION " + str(total_duration) + " " + str(done_duration) + " " + str(remaining),
        "COMPLETION " + str(completion),
        "MEDIAN " + str(median),
        "EARLIEST " + str(earliest),
    ]
    return "\n".join(lines)
