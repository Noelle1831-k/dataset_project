"""Integer statistical rollups and deterministic owner leaderboard rendering."""


def sorted_progress(registry):
    """Collect all progress values in ascending order."""
    values = []
    for task in registry.all_tasks():
        values.append(task.progress)
    values.sort()
    return values


def integer_mean(values):
    """Non-negative floor mean over a list, zero for an empty list."""
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def integer_median(values):
    """Lower-middle combination for even counts, all integer math."""
    if not values:
        return 0
    middle = len(values) // 2
    if len(values) % 2 == 0:
        return (values[middle - 1] + values[middle]) // 2
    return values[middle]


def percentile_nearest(values, percent):
    """Nearest-rank percentile using a non-negative integer index."""
    if not values:
        return 0
    rank = (percent * len(values) + 99) // 100 - 1
    if rank < 0:
        rank = 0
    return values[rank]


def outliers_count(values):
    """Count values outside the integer Tukey fences of the sample."""
    if not values:
        return 0
    q1 = values[(len(values) - 1) // 4]
    q3 = values[(3 * (len(values) - 1)) // 4]
    spread = q3 - q1
    low = q1 - spread
    high = q3 + spread
    count = 0
    for value in values:
        if value < low or value > high:
            count += 1
    return count


def team_header(registry, shown):
    """Build the aggregate LEADERBOARD summary line."""
    counts = registry.count_status()
    values = sorted_progress(registry)
    total = len(values)
    return ("LEADERBOARD "
            f"count={shown} tasks={total} pending={counts['PENDING']} "
            f"active={counts['ACTIVE']} done={counts['DONE']} "
            f"mean={integer_mean(values)} median={integer_median(values)} "
            f"p90={percentile_nearest(values, 90)} outliers={outliers_count(values)}")


def owner_rows(registry):
    """Compute owner score, completion, and remaining workload."""
    rows = []
    for owner in registry.owner_names():
        assigned = 0
        done = 0
        progress_total = 0
        load = 0
        for task_id in registry.owner_ids(owner):
            task = registry.get(task_id)
            if task is None:
                continue
            assigned += 1
            progress_total += task.progress
            if task.status == "DONE":
                done += 1
            load += task.priority * task.effort * (100 - task.progress) // 100
        if assigned == 0:
            continue
        score = progress_total * 100 // assigned
        rows.append((owner, score, done, assigned - done, load))
    rows.sort(key=lambda row: (-row[1], -row[2], row[4], row[0]))
    return rows


def leaderboard(registry, top):
    """Render team totals plus at most top ranked owner rows."""
    rows = owner_rows(registry)
    selected = rows[:top]
    lines = [team_header(registry, len(selected))]
    rank = 1
    for owner, score, done, active, load in selected:
        lines.append(f"RANK rank={rank} owner={owner} score={score} "
                     f"done={done} active={active} load={load}")
        rank += 1
    return lines
