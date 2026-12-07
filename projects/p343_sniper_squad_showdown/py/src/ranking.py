"""Deterministic multi-key ranking of squad members."""

import parser


def order_key(rec):
    """Score descending, kills descending, identifier ascending."""
    return (-rec["score"], -rec["kills"], rec["id"])


def ordered(state):
    """Return snipers sorted by the canonical ranking key."""
    rows = []
    for s in state["snipers"]:
        rows.append(s)
    rows.sort(key=order_key)
    return rows


def leader(state):
    """Identifier of the top ranked sniper, or NONE."""
    rows = ordered(state)
    if len(rows) == 0:
        return "NONE"
    return rows[0]["id"]


def query_rank(state, toks):
    """QUERY RANK <k> prints at most k ranked snipers."""
    if len(toks) != 3:
        return ["ERR SYNTAX"]
    ok_k, limit = parser.parse_range(toks[2], 0, 24)
    if not ok_k:
        return ["ERR DOMAIN"]
    rows = ordered(state)
    if limit == 0 or len(rows) == 0:
        return ["RANK EMPTY"]
    out = []
    position = 1
    while position <= limit and position <= len(rows):
        rec = rows[position - 1]
        out.append("RANK %d %s %d %d" % (position, rec["id"], rec["score"], rec["kills"]))
        position += 1
    return out
