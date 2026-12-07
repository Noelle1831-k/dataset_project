"""Aggregate statistics and extension report formatting."""

def median_size(sizes):
    if not sizes:
        return 0
    ordered = sorted(sizes)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def cmd_stats(store, args):
    if len(args) > 0:
        return ["ERR BAD_ARG"]
    count = store.count()
    if count == 0:
        return ["OK count=0 total=0 mean=0 median=0 max=0 min=0"]
    total = store.total_bytes()
    mean = total // count
    sizes = store.sizes()
    median = median_size(sizes)
    largest = sizes[0]
    smallest = sizes[0]
    for size in sizes:
        if size > largest:
            largest = size
        if size < smallest:
            smallest = size
    return [
        "OK count=%d total=%d mean=%d median=%d max=%d min=%d"
        % (count, total, mean, median, largest, smallest)
    ]


def ext_table(store):
    table = {}
    for record in store.all_records():
        ext = record["ext"]
        if ext not in table:
            table[ext] = [0, 0]
        table[ext][0] += 1
        table[ext][1] += record["size"]
    return table


def ext_rows(store):
    table = ext_table(store)
    rows = []
    for ext in table:
        rows.append((table[ext][1], ext, table[ext][0]))
    rows.sort(key=lambda row: (-row[0], row[1]))
    return rows


def cmd_ext(store, args):
    if len(args) > 0:
        return ["ERR BAD_ARG"]
    rows = ext_rows(store)
    lines = ["OK %d" % len(rows)]
    for total, ext, count in rows:
        lines.append("%s %d %d" % (ext, count, total))
    return lines


def summary(store):
    count = store.count()
    total = store.total_bytes()
    if count == 0:
        return "empty total=0"
    return "files=%d total=%d avg=%d" % (count, total, total // count)
