"""Filtering, listing and detail formatting for the QUERY command."""

from ranking import score, sort_items


def select_items(items, state, agent):
    picked = []
    for item in items:
        if state != "ALL" and item.state != state:
            continue
        if agent is not None and item.agent != agent:
            continue
        picked.append(item)
    return picked


def format_detail(item):
    return "T %s %d %s %s %d %d %d %s" % (
        item.tid,
        item.priority,
        item.state,
        item.agent,
        item.minutes,
        item.escalated,
        score(item),
        item.subject,
    )


def run_query(store, args):
    if len(args) < 1 or len(args) > 2:
        return False, ["ERR SYNTAX"]
    state = args[0]
    if state != "ALL" and state not in ("OPEN", "PENDING", "RESOLVED", "CLOSED"):
        return False, ["ERR STATE"]
    agent = args[1] if len(args) == 2 else None
    picked = select_items(store.items, state, agent)
    ordered = sort_items(picked)
    lines = ["OK QUERY %d" % len(ordered)]
    for item in ordered:
        lines.append(format_detail(item))
    return True, lines
