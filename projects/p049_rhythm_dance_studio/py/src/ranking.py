"""Deterministic multi-key ranking of studio entities."""
from store import booked_count


def ranked_classes(state):
    """Order classes by revenue, then sessions, then ascending id."""
    return sorted(state["classes"], key=lambda item: (-item["revenue"], -item["sessions"], item["id"]))


def ranked_instructors(state):
    """Order instructors by revenue, then sessions, then ascending id."""
    return sorted(state["instructors"], key=lambda item: (-item["revenue"], -item["sessions"], item["id"]))


def top_classes(state, limit):
    """Format up to limit class ranking rows."""
    rows = ranked_classes(state)
    chosen = rows[:min(limit, len(rows))]
    lines = ["TOP CLASSES count=" + str(len(chosen))]
    position = 0
    for record in chosen:
        position += 1
        lines.append("CLASS_RANK " + str(position) + " " + record["id"] +
                     " revenue=" + str(record["revenue"]) + " sessions=" +
                     str(record["sessions"]) + " booked=" + str(booked_count(record)))
    return lines


def top_instructors(state, limit):
    """Format up to limit instructor ranking rows."""
    rows = ranked_instructors(state)
    chosen = rows[:min(limit, len(rows))]
    lines = ["TOP INSTRUCTORS count=" + str(len(chosen))]
    position = 0
    for record in chosen:
        position += 1
        lines.append("INSTRUCTOR_RANK " + str(position) + " " + record["id"] +
                     " revenue=" + str(record["revenue"]) + " sessions=" +
                     str(record["sessions"]) + " skill=" + str(record["skill"]))
    return lines
