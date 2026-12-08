"""Predicate filtering, stable sorting and top-K enemy queries."""


FILTERS = ("all", "alive", "dead", "elite", "boss", "grunt")
SORTS = ("id", "hp", "bounty")


def _select(registry, mode):
    if mode == "all":
        return list(registry.enemies)
    if mode == "alive":
        return registry.alive()
    if mode == "dead":
        return registry.dead()
    return [enemy for enemy in registry.alive() if enemy.kind == mode]


def render_enemy(enemy):
    """Render one canonical enemy row."""
    return f"ENEMY id={enemy.eid} kind={enemy.kind} hp={enemy.hp} max={enemy.max_hp} pos={enemy.x},{enemy.y} bounty={enemy.bounty} status={enemy.status}"


def run_query(state, registry, pairs, decode_int, validate_keys):
    """Validate and execute one sorted query; return (ok, code, lines)."""
    if not state.initialized:
        return False, "NOT_INIT", []
    if not validate_keys(pairs, (), ("filter", "sort", "limit", "order")):
        return False, "SYNTAX", []
    mode = pairs.get("filter", "all").lower()
    sort_key = pairs.get("sort", "id").lower()
    order = pairs.get("order", "asc").lower()
    limit = decode_int(pairs.get("limit", "0"), 0, 20)
    if mode not in FILTERS or sort_key not in SORTS or order not in ("asc", "desc") or limit is None:
        return False, "RANGE", []
    rows = _select(registry, mode)
    rows.sort(key=lambda enemy: enemy.eid)
    if sort_key != "id":
        rows.sort(key=lambda enemy: getattr(enemy, sort_key), reverse=order == "desc")
    elif order == "desc":
        rows.sort(key=lambda enemy: enemy.eid, reverse=True)
    matched = len(rows)
    if limit > 0:
        rows = rows[:limit]
    lines = [f"OK QUERY matched={matched} shown={len(rows)}"]
    for enemy in rows:
        lines.append(render_enemy(enemy))
    lines.append("END QUERY")
    return True, "", lines
