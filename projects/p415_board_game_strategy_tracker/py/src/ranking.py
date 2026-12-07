from parser import err, in_range, parse_int, upper

MODES = ("POINTS", "SCORE", "RISK")


def metric(play, mode):
    if mode == "SCORE":
        return play["points"] * 10 - play["risk"] * 3
    if mode == "RISK":
        return play["risk"]
    return play["points"]


def order_key(play, mode):
    """Primary key encodes direction; ties fall back to turn then id."""
    value = metric(play, mode)
    if mode == "RISK":
        return (value, play["turn"], play["id"])
    return (-value, play["turn"], play["id"])


def rank(store, mode, limit):
    ranked = []
    for play in store.plays:
        ranked.append(play)
    ranked.sort(key=lambda p: order_key(p, mode))
    if limit < len(ranked):
        ranked = ranked[:limit]
    return ranked


def render(rows, mode):
    lines = ["T " + str(len(rows))]
    pos = 1
    for play in rows:
        lines.append(str(pos) + " " + play["id"] + " " + play["name"]
                     + " " + str(play["points"]) + " " + str(play["risk"])
                     + " " + str(play["turn"]) + " "
                     + str(metric(play, mode)))
        pos += 1
    return lines


def do_top(store, fields):
    if len(fields) != 3:
        return [err("SYNTAX")]
    limit = parse_int(fields[1])
    if limit is None:
        return [err("ARG")]
    if not in_range(limit, 1, 1000):
        return [err("RANGE")]
    mode = upper(fields[2])
    if mode not in MODES:
        return [err("MODE")]
    rows = rank(store, mode, limit)
    return render(rows, mode)
