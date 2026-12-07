"""Integer aggregate statistics and directory report formatting."""

def median_size(sizes):
    if not sizes:
        return 0
    ordered = sorted(sizes)
    n = len(ordered)
    if n % 2 == 1:
        return ordered[n // 2]
    low = ordered[n // 2 - 1]
    high = ordered[n // 2]
    return (low + high) // 2


def compute(store):
    rows = store.live()
    total = 0
    maximum = 0
    sizes = []
    folders = set()
    for entry in rows:
        total += entry.size
        sizes.append(entry.size)
        if entry.size > maximum:
            maximum = entry.size
        folders.add(entry.folder)
    count = len(rows)
    mean = 0
    if count > 0:
        mean = total // count
    return {
        "total": total,
        "count": count,
        "max": maximum,
        "mean": mean,
        "median": median_size(sizes),
        "dirs": len(folders),
    }


def stats_line(store):
    data = compute(store)
    return "OK %d %d %d %d %d %d" % (data["total"], data["count"], data["max"],
                                     data["mean"], data["median"], data["dirs"])


def group_dirs(store):
    groups = {}
    for entry in store.live():
        if entry.folder in groups:
            slot = groups[entry.folder]
            slot[0] += 1
            slot[1] += entry.size
        else:
            groups[entry.folder] = [1, entry.size]
    report = []
    for folder in groups:
        slot = groups[folder]
        avg = slot[1] // slot[0] if slot[0] > 0 else 0
        report.append((folder, slot[0], slot[1], avg))
    report.sort(key=lambda row: (-row[2], row[0]))
    return report


def dirs_lines(store):
    report = group_dirs(store)
    lines = ["OK %d" % len(report)]
    for folder, count, total, avg in report:
        lines.append("%s %d %d %d" % (folder, count, total, avg))
    return lines
