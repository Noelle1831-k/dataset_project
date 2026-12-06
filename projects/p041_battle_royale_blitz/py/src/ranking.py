"""Deterministic multi-key ranking: kills, hp, weapon tier, id ascending."""
try:
    from . import query
except ImportError:
    import query

DEFAULT_LIMIT = 10


def rank_key(p):
    return (-p["kills"], -p["hp"], -p["weapon"], p["id"])


def order(players):
    return sorted(players, key=rank_key)


def top(players, limit):
    rows = order(players)
    if limit < 0:
        limit = 0
    if limit > len(rows):
        limit = len(rows)
    return rows[:limit]


def render_row(pos, p):
    return ("RANK " + str(pos) + " " + p["id"] + " " + str(p["kills"]) + " " +
            str(p["hp"]) + " " + str(p["weapon"]) + " " + p["squad"])


def do_rank(a, args):
    if len(args) > 1:
        return ["ERR BAD_ARGS"]
    limit = DEFAULT_LIMIT
    if len(args) == 1:
        tok = args[0]
        body = tok
        if body and (body[0] == "-" or body[0] == "+"):
            body = body[1:]
        if not body:
            return ["ERR BAD_ARGS"]
        for ch in body:
            if ch < "0" or ch > "9":
                return ["ERR BAD_ARGS"]
        limit = int(tok)
        if limit < 0:
            return ["ERR BAD_ARGS"]
    if a is None:
        return ["ERR NO_INIT"]
    rows = top(query.alive(a), limit)
    lines = []
    pos = 1
    for p in rows:
        lines.append(render_row(pos, p))
        pos += 1
    lines.append("OK RANK " + str(len(rows)))
    return lines
