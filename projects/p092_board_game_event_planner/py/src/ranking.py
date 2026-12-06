"""Deterministic integer-only suitability ranking for game recommendations."""
from parser import parse_int
from store import find_event, party_of, find_player

MAX_K = 10


def avg_tier_milli(state, eid):
    rows = party_of(state, eid)
    if not rows:
        return 0
    total = 0
    for row in rows:
        total += find_player(state, row["pid"])["tier"]
    return total * 1000 // len(rows)


def score_game(ev, game, party, avg_milli):
    """All operands non-negative so divisions are exact and portable."""
    fit = 100 - abs(2 * party - (game["minp"] + game["maxp"]))
    if fit < 0:
        fit = 0
    target = (avg_milli * 2 + 500) // 1000
    cx = 50 - 5 * abs(game["complexity"] - target)
    if cx < 0:
        cx = 0
    dur = (ev["minutes"] - game["minutes"]) * 100 // ev["minutes"]
    return fit * 3 + cx * 2 + dur


def candidates(state, ev, party):
    rows = []
    for game in state.games.values():
        if party < game["minp"] or party > game["maxp"]:
            continue
        if game["minutes"] > ev["minutes"]:
            continue
        rows.append(game)
    return rows


def cmd_recommend(state, tokens):
    if len(tokens) != 2 and len(tokens) != 3:
        return False, ["ERR BAD_ARGS"]
    eid = tokens[1]
    k = 3
    if len(tokens) == 3:
        k = parse_int(tokens[2], 1, MAX_K)
        if k is None:
            return False, ["ERR BAD_ARGS"]
    ev = find_event(state, eid)
    if ev is None:
        return False, ["ERR NO_EVENT"]
    party = len(party_of(state, eid))
    if party == 0:
        return False, ["ERR NO_ATTENDEES"]
    avg_milli = avg_tier_milli(state, eid)
    pool = candidates(state, ev, party)
    pool.sort(key=lambda game: (-score_game(ev, game, party, avg_milli),
                                game["minutes"], game["id"]))
    picked = pool[:k]
    lines = ["REC %s n=%d party=%d" % (eid, len(picked), party)]
    for game in picked:
        value = score_game(ev, game, party, avg_milli)
        lines.append("G %s %d %d %s" % (game["id"], value, game["minutes"], game["title"]))
    return True, lines
