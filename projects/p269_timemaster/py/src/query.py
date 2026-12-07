"""Filtering and listing queries over the task table."""

import store
import ranking


def matches_tag(task, tag_filter):
    """The wildcard '*' bypasses the tag predicate entirely."""
    if tag_filter == "*":
        return True
    return task["tag"] == tag_filter


def select_tasks(state, tag_filter):
    """Every task of the requested tag, ordered by the shared ranking key."""
    picked = []
    for task in state["tasks"]:
        if matches_tag(task, tag_filter):
            picked.append(task)
    return ranking.sort_tasks(picked)


def list_report(state, tag_filter):
    """Render `OK LIST <n>` followed by one TASK row per match."""
    rows = select_tasks(state, tag_filter)
    lines = ["OK LIST %d" % len(rows)]
    for task in rows:
        lines.append("TASK %s %d %d %d %s %s" % (
            task["id"], task["prio"], task["rem"],
            task["deadline"], task["tag"], task["state"]))
    return lines


def summarize_state(state, stack_depth):
    """Compact one-line snapshot of the whole engine."""
    active = len(store.active_tasks(state))
    return "OK STATE %d %d %d %d %d %d" % (
        state["day"], state["capacity"], state["score"],
        state["used"], active, stack_depth)
