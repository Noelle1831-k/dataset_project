"""Aggregate statistics, fixed-point average formatting and load buckets."""

BUCKET = 120
BUCKETS = 12


def average_hundredths(total, count):
    if count <= 0:
        return 0
    return (total * 100 + count // 2) // count


def format_average(total, count):
    value = average_hundredths(total, count)
    return "{}.{:02d}".format(value // 100, value % 100)


def load_buckets(tasks):
    counts = [0] * BUCKETS
    for task in tasks:
        if task.slot <= 0:
            continue
        idx = task.slot // BUCKET
        if idx >= BUCKETS:
            idx = BUCKETS - 1
        counts[idx] += 1
    return counts


def busiest(counts):
    best = 0
    idx = -1
    for i in range(len(counts)):
        if counts[i] > best:
            best = counts[i]
            idx = i
    minute = idx * BUCKET if idx >= 0 else 0
    return minute, best


def do_stats(store, args, emit):
    if len(args) != 0:
        emit("ERR ARGS")
        return
    tasks = store.ordered()
    total_p = 0
    total_g = 0
    total_d = 0
    allocated = 0
    counts = {"plan": 0, "active": 0, "progressing": 0, "done": 0}
    for task in tasks:
        total_p += task.priority
        total_g += task.progress
        total_d += task.duration
        counts[task.status()] += 1
        if task.slot > 0:
            allocated += 1
    emit("STATS {} {} {} {} {}".format(store.size(), format_average(total_p, len(tasks)),
                                      format_average(total_g, len(tasks)), total_d, allocated))
    emit("S plan={} active={} progressing={} done={}".format(
        counts["plan"], counts["active"], counts["progressing"], counts["done"]))


def do_report(store, args, emit):
    if len(args) != 0:
        emit("ERR ARGS")
        return
    counts = load_buckets(store.ordered())
    emit("REPORT {}".format(len(counts)))
    for i in range(len(counts)):
        emit("LOAD {} {}".format(i * BUCKET, counts[i]))
    minute, best = busiest(counts)
    emit("BUSIEST {} {}".format(minute, best))
