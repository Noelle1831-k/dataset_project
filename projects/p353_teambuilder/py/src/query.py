"""Read-only roster projections: listings and single-record lookup."""

from parser import is_role, parse_int
from store import find_athlete


def athlete_line(athlete):
    return "ATHLETE %d %s %s %d %d %d" % (
        athlete["id"],
        athlete["name"],
        athlete["role"],
        athlete["cost"],
        athlete["skill"],
        athlete["matches"],
    )


def list_lines(state, args):
    """STATE LIST [role] — ascending id, optional role filter."""
    if len(args) > 1:
        return ["ERR SYNTAX"]
    role = None
    if len(args) == 1:
        if not is_role(args[0]):
            return ["ERR ROLE"]
        role = args[0]
    shown = 0
    lines = []
    ordered = sorted(state["roster"], key=lambda item: item["id"])
    for athlete in ordered:
        if role is not None and athlete["role"] != role:
            continue
        lines.append(athlete_line(athlete))
        shown += 1
    lines.append("END %d" % shown)
    return lines


def show_lines(state, args):
    """STATE SHOW <id> — one record or ERR NO_ID."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    aid = parse_int(args[0], 1, 9999)
    if aid is None:
        return ["ERR RANGE"]
    athlete = find_athlete(state, aid)
    if athlete is None:
        return ["ERR NO_ID"]
    return [athlete_line(athlete)]


def role_counts(state):
    """Per-role head counts used by the report formatter."""
    counts = {"FWD": 0, "MID": 0, "DEF": 0, "GK": 0}
    for athlete in state["roster"]:
        role = athlete["role"]
        if role in counts:
            counts[role] += 1
    return counts
