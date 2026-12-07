"""Integer-exact statistics, group distributions and report formatting."""

from parser import is_ident


def trunc_div(numer, denom):
    """Truncate toward zero so Python matches C/C++/JS integer division."""
    if denom <= 0:
        return 0
    negative = numer < 0
    magnitude = -numer if negative else numer
    quotient = magnitude // denom
    if negative:
        return -quotient
    return quotient


def format_scaled(units):
    """Render a value scaled by 100 as a fixed two-decimal string."""
    negative = units < 0
    magnitude = -units if negative else units
    whole = magnitude // 100
    frac = magnitude % 100
    text = "%d.%02d" % (whole, frac)
    if negative:
        return "-" + text
    return text


def compute_summary(values):
    """Summarize a non-empty integer list; smaller value wins mode ties."""
    ordered = sorted(values)
    count = len(ordered)
    total = 0
    for value in ordered:
        total += value
    minimum = ordered[0]
    maximum = ordered[count - 1]
    mean = trunc_div(total * 100, count)
    if count % 2 == 1:
        median = ordered[count // 2] * 100
    else:
        median = (ordered[count // 2 - 1] + ordered[count // 2]) * 50
    counts = {}
    for value in ordered:
        if value in counts:
            counts[value] += 1
        else:
            counts[value] = 1
    mode = ordered[0]
    best = 0
    for value in ordered:
        if counts[value] > best:
            best = counts[value]
            mode = value
    return {
        "count": count,
        "sum": total,
        "min": minimum,
        "max": maximum,
        "mean": mean,
        "median": median,
        "mode": mode,
        "range": maximum - minimum,
    }


def do_summary(store, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name):
        return "ERR BAD_ARG"
    dataset = store.find(name)
    if dataset is None:
        return "ERR NO_DS"
    if dataset.size() == 0:
        return "ERR NO_DATA"
    values = []
    for record in dataset.records:
        values.append(record.value)
    stats = compute_summary(values)
    return (
        "OK SUMMARY %s count=%d sum=%d min=%d max=%d mean=%s "
        "median=%s mode=%d range=%d" % (
            name, stats["count"], stats["sum"], stats["min"],
            stats["max"], format_scaled(stats["mean"]),
            format_scaled(stats["median"]), stats["mode"], stats["range"]))


def do_groups(store, tokens):
    if len(tokens) != 2:
        return "ERR SYNTAX"
    name = tokens[1]
    if not is_ident(name):
        return "ERR BAD_ARG"
    dataset = store.find(name)
    if dataset is None:
        return "ERR NO_DS"
    total = dataset.size()
    if total == 0:
        return "ERR NO_DATA"
    counts = {}
    for record in dataset.records:
        if record.group in counts:
            counts[record.group] += 1
        else:
            counts[record.group] = 1
    distinct = len(counts)
    rows = sorted(counts.items(), key=lambda pair: (-pair[1], pair[0]))
    lines = ["OK GROUPS %d" % distinct]
    for group in rows:
        label = group[0]
        hits = group[1]
        percent = hits * 10000 // total
        lines.append("GROUP %s %d %d" % (label, hits, percent))
    lines.append("END")
    return "\n".join(lines)
