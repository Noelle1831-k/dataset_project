"""Integer-only statistical rollups and canonical report formatters."""

from lexer import parse_word, reject_keys


def median(values):
    """Return the lower median of sorted integer values, or zero."""
    if not values:
        return 0
    values = sorted(values)
    return values[(len(values) - 1) // 2]


def board_report(engine):
    """Render aggregate unit, claim, energy and power statistics."""
    units = engine.registry.ordered()
    powers = [unit.power for unit in units]
    total = 0
    claimed = 0
    for unit in units:
        total += unit.power
        if unit.claimed:
            claimed += 1
    count = len(units)
    average = total // count if count else 0
    maximum = max(powers) if powers else 0
    lines = ["REPORT tick=%d units=%d claimed=%d energy=%d avg=%d median=%d max=%d" % (
        engine.world.tick, count, claimed, engine.world.energy,
        average, median(powers), maximum)]
    return None, lines


def unit_report(engine, pairs):
    """Render a detailed record for one registered unit."""
    err = reject_keys(pairs, ("id",))
    if err:
        return err, []
    uid = parse_word(pairs.get("id"))
    if uid is None:
        return "ARG", []
    unit = engine.registry.get(uid)
    if unit is None:
        return "NOTFOUND", []
    lines = ["REPORT %s team=%s r=%d c=%d power=%d cost=%d moves=%d claimed=%d score=%d" % (
        unit.uid, unit.team, unit.r, unit.c, unit.power, unit.cost,
        unit.moves, unit.claimed, engine.score_of(unit))]
    return None, lines


def report(engine, pairs):
    """Dispatch aggregate versus per-unit reporting."""
    if not engine.world.ready:
        return "INIT", []
    if "id" in pairs:
        return unit_report(engine, pairs)
    if pairs:
        return "ARG", []
    return board_report(engine)
