try:
    from .store import progress_of
except ImportError:
    from store import progress_of


def summarize(store):
    tasks = store["tasks"]
    total = len(tasks)
    open_count = 0
    done_count = 0
    estimate_sum = 0
    logged_sum = 0
    progress_sum = 0
    overdue = 0
    for task in tasks.values():
        if task["status"] == "DONE":
            done_count += 1
        else:
            open_count += 1
            if task["deadline"] < store["now"]:
                overdue += 1
        estimate_sum += task["estimate"]
        logged_sum += task["logged"]
        progress_sum += progress_of(task)
    average = 0
    if total > 0:
        average = progress_sum // total
    return {
        "tasks": total,
        "members": len(store["members"]),
        "open": open_count,
        "done": done_count,
        "est": estimate_sum,
        "logged": logged_sum,
        "avg": average,
        "overdue": overdue,
    }


def format_stats(info):
    keys = ("tasks", "members", "open", "done", "est", "logged", "avg", "overdue")
    labels = ("tasks", "members", "open", "done", "est", "logged", "avg_progress", "overdue")
    parts = []
    for index in range(len(keys)):
        parts.append("%s=%d" % (labels[index], info[keys[index]]))
    return "STATS " + " ".join(parts)


def cmd_stats(store, args):
    if len(args) != 0:
        return "ERR ARG"
    return format_stats(summarize(store))
