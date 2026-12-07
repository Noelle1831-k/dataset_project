"""Integer-only aggregate reports."""

from ranking import top_lines


def event_stats(store):
    values = [event["gain"] for event in store.events]
    count = len(values)
    total = sum(values)
    best = max(values) if values else 0
    mean = total // count if count else 0
    values.sort()
    if count == 0:
        median = 0
    elif count % 2 == 1:
        median = values[count // 2]
    else:
        median = (values[count // 2 - 1] + values[count // 2]) // 2
    return count, total, best, mean, median


def cmd_stats(tokens, store):
    if not store.ready:
        return ["ERR NO_INIT"]
    if len(tokens) != 1:
        return ["ERR SYNTAX"]
    count, total, best, mean, median = event_stats(store)
    active = store.active if store.active is not None else "-"
    head = "STATS events=%d total=%d best=%d mean=%d median=%d pos=%d track=%d tire=%d active=%s" % (
        count, total, best, mean, median, store.pos, store.track, store.tire, active)
    return [head] + top_lines(store)
