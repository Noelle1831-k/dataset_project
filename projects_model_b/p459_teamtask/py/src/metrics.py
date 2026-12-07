"""Statistical rollups and canonical output formatters."""


def dashboard(tasks, owner):
    owned = [task for task in tasks if task.owner == owner]
    total = len(owned)
    done = 0
    open_count = 0
    total_points = 0
    done_points = 0
    for task in owned:
        total_points += task.points
        if task.status == "DONE":
            done += 1
            done_points += task.points
        else:
            open_count += 1
    values = sorted(task.points for task in owned)
    median = values[(total - 1) // 2] if total else 0
    p90_index = (9 * total + 9) // 10 - 1 if total else 0
    p90 = values[p90_index] if total else 0
    completion = done * 10000 // total if total else 0
    return {
        "member": owner, "tasks": total, "open": open_count, "done": done,
        "points": total_points, "done_points": done_points,
        "completion": completion, "median": median, "p90": p90,
    }


def format_task(task):
    return task.render()


def format_dashboard(summary):
    return (
        "MEMBER %s TASKS %d OPEN %d DONE %d POINTS %d DONE_POINTS %d "
        "COMPLETION %d MEDIAN %d P90 %d"
        % (summary["member"], summary["tasks"], summary["open"], summary["done"],
           summary["points"], summary["done_points"], summary["completion"],
           summary["median"], summary["p90"])
    )


def format_rank(position, row):
    return "RANK %d %s DONE %d POINTS %d" % (position, row[0], row[1], row[2])


def format_count(count):
    return "COUNT %d" % count
