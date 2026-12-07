from parser import arg_count, parse_nonneg


def build_rows(store):
    rows = []
    for tid in store.team_ids():
        team = store.teams[tid]
        points = 3 * team["w"] + team["d"]
        goal_diff = team["gf"] - team["ga"]
        rows.append((tid, points, goal_diff))
    rows.sort(key=lambda row: (-row[1], -row[2], row[0]))
    return rows


def cmd_rank(tokens, store, hist):
    if not arg_count(tokens, 1):
        return ["ERR ARG_COUNT"]
    limit = parse_nonneg(tokens[1])
    if limit is None:
        return ["ERR BAD_INT"]
    rows = build_rows(store)
    shown = len(rows)
    if limit < shown:
        shown = limit
    lines = ["RANK %d" % shown]
    pos = 0
    while pos < shown:
        tid = rows[pos][0]
        points = rows[pos][1]
        goal_diff = rows[pos][2]
        lines.append("RANK %d %s %d %d" % (pos + 1, tid, points, goal_diff))
        pos += 1
    return lines
