"""Predicate filtering, multi-key sorting and top-K leaderboards."""

from lexer import parse_int, parse_team, reject_keys


def parse_claimed(text):
    """Decode a strict binary claimed flag."""
    if text == "0":
        return 0
    if text == "1":
        return 1
    return None


def filter_units(engine, pairs):
    """Evaluate FILTER predicates and render canonical matching records."""
    if not engine.world.ready:
        return "INIT", []
    allowed = ("team", "min_power", "max_power", "claimed")
    err = reject_keys(pairs, allowed)
    if err:
        return err, []
    team = None
    if "team" in pairs:
        team = parse_team(pairs["team"])
        if team is None:
            return "ARG", []
    low = parse_int(pairs.get("min_power", "0"), 0, 10000)
    high = parse_int(pairs.get("max_power", "10000"), 0, 10000)
    claimed = None
    if "claimed" in pairs:
        claimed = parse_claimed(pairs["claimed"])
        if claimed is None:
            return "ARG", []
    if low is None or high is None or low > high:
        return "ARG", []
    matches = []
    for unit in engine.registry.ordered():
        if team is not None and unit.team != team:
            continue
        if unit.power < low or unit.power > high:
            continue
        if claimed is not None and unit.claimed != claimed:
            continue
        matches.append(unit)
    lines = ["FILTER %d" % len(matches)]
    for unit in matches:
        lines.append("MATCH %s %s %d %d %d %d %d" % (
            unit.uid, unit.team, unit.r, unit.c, unit.power,
            unit.claimed, engine.score_of(unit)))
    return None, lines


def rank_units(engine, pairs):
    """Apply deterministic score/power/identifier tie-breaking for RANK."""
    if not engine.world.ready:
        return "INIT", []
    err = reject_keys(pairs, ("k",))
    if err:
        return err, []
    k = parse_int(pairs.get("k", "3"), 1, 20)
    if k is None:
        return "ARG", []
    units = engine.registry.ordered()
    units.sort(key=lambda unit: (-engine.score_of(unit), -unit.power, unit.uid))
    taken = units[:k]
    lines = ["RANK %d" % len(taken)]
    position = 1
    for unit in taken:
        lines.append("RANK %d %s %d %s" % (
            position, unit.uid, engine.score_of(unit), unit.team))
        position += 1
    return None, lines
