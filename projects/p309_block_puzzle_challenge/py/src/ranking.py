"""Deterministic leaderboard ranking with explicit tie-breaking."""

from parser import parse_int


def sort_key(entry):
    return (-entry["score"], -entry["steps"], entry["game"])


def ranked_entries(state):
    ordered = sorted(state.leaderboard, key=sort_key)
    return ordered


def cmd_scores(state, args):
    if len(args) > 1:
        return ["ERR ARGS"]
    limit = 5
    if len(args) == 1:
        value = parse_int(args[0])
        if value is None:
            return ["ERR ARGS"]
        if value < 1 or value > 20:
            return ["ERR RANGE"]
        limit = value
    ordered = ranked_entries(state)
    lines = []
    pos = 0
    while pos < len(ordered) and pos < limit:
        entry = ordered[pos]
        lines.append(
            "RANK %d %d %d %d"
            % (pos + 1, entry["game"], entry["score"], entry["steps"])
        )
        pos += 1
    lines.append("TOTAL %d" % len(ordered))
    return lines
