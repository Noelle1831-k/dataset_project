"""Deterministic leaderboard construction with multi-key tie-breaking."""

from parser import parse_int


def best_by_car(garage):
    """Collapse the race ledger into one best (score, time) row per car id."""
    table = {}
    order = []
    for entry in garage.races:
        cid = entry["id"]
        if cid not in table:
            table[cid] = [entry["score"], entry["time"]]
            order.append(cid)
            continue
        row = table[cid]
        if entry["score"] > row[0]:
            row[0] = entry["score"]
            row[1] = entry["time"]
        elif entry["score"] == row[0] and entry["time"] < row[1]:
            row[1] = entry["time"]
    return table, order


def ranked_rows(garage):
    table, order = best_by_car(garage)
    rows = []
    for cid in order:
        score, time = table[cid]
        rows.append((cid, score, time))
    rows.sort(key=lambda row: (-row[1], row[2], row[0]))
    return rows


def cmd_rank(garage, args):
    if len(args) != 1:
        return "ERR BAD_ARG"
    k = parse_int(args[0])
    if k is None or k < 1 or k > 50:
        return "ERR BAD_ARG"
    rows = ranked_rows(garage)
    limit = k
    if limit > len(rows):
        limit = len(rows)
    lines = []
    index = 0
    while index < limit:
        cid, score, time = rows[index]
        lines.append("%d %s %d %d" % (index + 1, cid, score, time))
        index += 1
    lines.append("END RANK %d" % limit)
    return "\n".join(lines)
