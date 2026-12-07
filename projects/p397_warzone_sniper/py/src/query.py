"""Filtered, ranked target listing used by the QUERY command."""

from parser import parse_int, within
from store import ACTIVE
from ranking import rank_score, rank_targets


def command_query(args, state):
    """Apply distance and priority predicates, then emit a top-k ranking."""
    if not state["initialized"]:
        return ["ERR NOINIT"]
    if len(args) != 3:
        return ["ERR ARGS"]
    limit = parse_int(args[0])
    max_distance = parse_int(args[1])
    min_priority = parse_int(args[2])
    if limit is None or max_distance is None or min_priority is None:
        return ["ERR ARGS"]
    if not within(limit, 1, 64) or not within(max_distance, 1, 1500):
        return ["ERR RANGE"]
    if not within(min_priority, 1, 100):
        return ["ERR RANGE"]
    candidates = []
    for target in state["targets"]:
        if target["status"] != ACTIVE:
            continue
        if target["distance"] > max_distance:
            continue
        if target["priority"] < min_priority:
            continue
        candidates.append(target)
    selected = rank_targets(candidates, limit)
    lines = ["RESULT %d" % len(selected)]
    position = 1
    for target in selected:
        lines.append("RANK %d %s %d" %
                     (position, target["id"], rank_score(target)))
        position += 1
    return lines
