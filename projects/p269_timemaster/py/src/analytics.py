"""Aggregate statistics and per-tag roll-ups (integer arithmetic only)."""

import store


def stats_report(state):
    """Total/active/done/missed counters plus integer mean priority."""
    total = len(state["tasks"])
    active = store.count_state(state, store.ACTIVE)
    done = store.count_state(state, store.DONE)
    missed = store.count_state(state, store.MISSED)
    sum_rem = 0
    sum_spent = 0
    sum_prio = 0
    for task in state["tasks"]:
        sum_rem += task["rem"]
        sum_spent += task["spent"]
        sum_prio += task["prio"]
    avg = 0 if total == 0 else (sum_prio * 100) // total
    return "OK STATS %d %d %d %d %d %d %d %s" % (
        total, active, done, missed, sum_rem, sum_spent, avg, top_tag(state))


def top_tag(state):
    """Most populated tag; the lexicographically smallest wins a count tie."""
    counts = {}
    for task in state["tasks"]:
        counts[task["tag"]] = counts.get(task["tag"], 0) + 1
    best = "-"
    best_count = 0
    for tag in sorted(counts.keys()):
        if counts[tag] > best_count:
            best_count = counts[tag]
            best = tag
    return best


def tag_rows(state):
    """Group every task by tag, ordered by count desc then tag asc."""
    groups = {}
    for task in state["tasks"]:
        if task["tag"] not in groups:
            groups[task["tag"]] = {"count": 0, "minutes": 0, "spent": 0}
        row = groups[task["tag"]]
        row["count"] += 1
        row["minutes"] += task["minutes"]
        row["spent"] += task["spent"]
    tags = sorted(groups.keys(), key=lambda g: (-groups[g]["count"], g))
    return (tags, groups)


def tags_report(state):
    """Render the grouped roll-up as TAG lines."""
    tags, groups = tag_rows(state)
    lines = ["OK TAGS %d" % len(tags)]
    for tag in tags:
        row = groups[tag]
        lines.append("TAG %s %d %d %d" % (tag, row["count"], row["minutes"], row["spent"]))
    return lines
