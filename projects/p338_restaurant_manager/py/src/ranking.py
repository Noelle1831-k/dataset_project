"""Deterministic multi-key ranking of menu dishes."""

import query


def order_key(entry):
    return (-entry["net"], entry["name"])


def sorted_entries(state):
    entries = query.ranked_entries(state)
    entries.sort(key=order_key)
    return entries


def format_entry(pos, entry):
    return "RANK %d %s %d %d" % (pos, entry["name"], entry["net"], entry["plates"])


def rank_dishes(state, k):
    entries = sorted_entries(state)
    limit = k if k < len(entries) else len(entries)
    lines = []
    pos = 1
    while pos <= limit:
        lines.append(format_entry(pos, entries[pos - 1]))
        pos += 1
    if len(lines) == 0:
        return "EMPTY"
    return "\n".join(lines)
