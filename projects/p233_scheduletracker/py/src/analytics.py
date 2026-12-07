"""Aggregate statistics over the whole schedule."""

DAY_COUNT = 7


def median_of(values):
    """Lower-middle median for even sizes, integer division only."""
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    size = len(ordered)
    if size % 2 == 1:
        return ordered[size // 2]
    return (ordered[size // 2 - 1] + ordered[size // 2]) // 2


def busiest_day(store):
    """Day with the largest open duration, lowest day wins ties."""
    best_day = -1
    best_value = -1
    day = 0
    while day < DAY_COUNT:
        tasks = store.day_tasks(day)
        if len(tasks) > 0:
            open_dur = 0
            for task in tasks:
                if task["status"] == "OPEN":
                    open_dur += task["dur"]
            if open_dur > best_value:
                best_value = open_dur
                best_day = day
        day += 1
    return best_day


def stats(store):
    """Emit the S key value report block."""
    count = store.size()
    done = 0
    total_dur = 0
    open_dur = 0
    durs = []
    days = [0] * DAY_COUNT
    for task in store.all_tasks():
        total_dur += task["dur"]
        durs.append(task["dur"])
        days[task["day"]] += 1
        if task["status"] == "DONE":
            done += 1
        else:
            open_dur += task["dur"]
    used_days = 0
    for value in days:
        if value > 0:
            used_days += 1
    mean = 0
    if count > 0:
        mean = total_dur // count
    lines = [
        "S count " + str(count),
        "S done " + str(done),
        "S open " + str(count - done),
        "S totalDur " + str(total_dur),
        "S openDur " + str(open_dur),
        "S meanDur " + str(mean),
        "S medianDur " + str(median_of(durs)),
        "S days " + str(used_days),
        "S busiest " + str(busiest_day(store)),
    ]
    return lines
