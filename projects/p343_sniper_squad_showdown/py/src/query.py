"""Read-only listing, lookup and state inspection queries."""

import parser
import store


def query_snipers(state):
    """Emit one record per sniper in insertion order."""
    out = []
    for s in state["snipers"]:
        out.append("SNIPER %s %d %s %d %d %d %d %s" % (
            s["id"], s["skill"], s["rifle"], s["ammo"],
            s["kills"], s["misses"], s["score"], s["status"]))
    if len(out) == 0:
        out.append("SNIPER EMPTY")
    return out


def query_targets(state):
    """Emit one record per target in insertion order."""
    out = []
    for t in state["targets"]:
        out.append("TARGET %s %d %d %d %d %s" % (
            t["id"], t["x"], t["y"], t["value"], t["armor"], t["state"]))
    if len(out) == 0:
        out.append("TARGET EMPTY")
    return out


def query_find(state, toks):
    """FIND <minSkill>: snipers at or above the skill floor."""
    if len(toks) != 3:
        return ["ERR SYNTAX"]
    ok_s, floor = parser.parse_range(toks[2], 0, 100)
    if not ok_s:
        return ["ERR DOMAIN"]
    matched = []
    for s in state["snipers"]:
        if s["skill"] >= floor:
            matched.append(s)
    if len(matched) == 0:
        return ["FIND EMPTY"]
    matched.sort(key=lambda rec: (-rec["skill"], rec["id"]))
    out = []
    for rec in matched:
        out.append("FIND %s %d %s" % (rec["id"], rec["skill"], rec["rifle"]))
    return out


def query_state(state):
    """Two line mission summary."""
    active = store.count_targets(state, "ACTIVE")
    eliminated = store.count_targets(state, "ELIMINATED")
    escaped = store.count_targets(state, "ESCAPED")
    return [
        "STATE mission %s difficulty %d tick %d limit %d status %s alert %d" % (
            state["mission"], state["difficulty"], state["tick"],
            state["tick_limit"], state["status"], state["alert"]),
        "STATE snipers %d targets %d active %d eliminated %d escaped %d" % (
            len(state["snipers"]), len(state["targets"]),
            active, eliminated, escaped),
    ]


def dispatch(state, toks):
    """Route a QUERY subcommand."""
    import ranking
    import analytics
    if len(toks) < 2:
        return ["ERR SYNTAX"]
    sub = toks[1].upper()
    if sub == "SNIPERS":
        if len(toks) != 2:
            return ["ERR SYNTAX"]
        return query_snipers(state)
    if sub == "TARGETS":
        if len(toks) != 2:
            return ["ERR SYNTAX"]
        return query_targets(state)
    if sub == "RANK":
        return ranking.query_rank(state, toks)
    if sub == "FIND":
        return query_find(state, toks)
    if sub == "STATE":
        if len(toks) != 2:
            return ["ERR SYNTAX"]
        return query_state(state)
    if sub == "STATS":
        if len(toks) != 2:
            return ["ERR SYNTAX"]
        return analytics.query_stats(state)
    return ["ERR UNKNOWN"]
