"""Deterministic leaderboard ordering with explicit tie-breaking."""


def better(left, right):
    if left["score"] != right["score"]:
        return left["score"] > right["score"]
    return left["run_id"] < right["run_id"]


def rank_runs(runs, limit):
    ordered = list(runs)
    index = 1
    while index < len(ordered):
        current = ordered[index]
        pos = index - 1
        while pos >= 0 and better(current, ordered[pos]):
            ordered[pos + 1] = ordered[pos]
            pos -= 1
        ordered[pos + 1] = current
        index += 1
    shown = limit if limit < len(ordered) else len(ordered)
    return ordered[:shown]


def format_rank(entries):
    lines = ["RANK %d" % len(entries)]
    position = 1
    for entry in entries:
        lines.append(
            "%d %d %d %s %s"
            % (position, entry["run_id"], entry["score"], entry["car"], entry["track"])
        )
        position += 1
    return lines
