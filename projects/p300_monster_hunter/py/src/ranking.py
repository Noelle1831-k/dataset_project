"""Top-K bounty ranking with deterministic multi-key tie-breaking."""

from parser import err, in_range, parse_args
from query import hunted_roster
from store import MAX_UNDO


def bounty_of(mon):
    """Slain monsters are worth their reward plus a threat bonus."""
    return mon["reward"] + mon["threat"] * 100


def rank_rows(world, limit):
    """Bounty desc, threat desc, id asc — total order, no ties remain."""
    rows = []
    for mon in hunted_roster(world):
        rows.append(
            {
                "id": mon["id"],
                "threat": mon["threat"],
                "bounty": bounty_of(mon),
            }
        )

    ordered = sorted(rows, key=lambda row: (-row["bounty"], -row["threat"], row["id"]))
    if limit < len(ordered):
        return ordered[:limit]
    return ordered


def handle_rank(world, tokens):
    args = parse_args(tokens, 1)
    if args is None:
        return err("ARGS")

    limit = args[0]
    if not in_range(limit, 1, MAX_UNDO):
        return err("RANGE")

    rows = rank_rows(world, limit)
    lines = ["TOP %d" % len(rows)]
    for i in range(len(rows)):
        row = rows[i]
        lines.append("R %d %d %d %d" % (i + 1, row["id"], row["bounty"], row["threat"]))
    return lines

