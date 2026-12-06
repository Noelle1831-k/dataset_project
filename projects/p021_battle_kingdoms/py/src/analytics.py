"""Aggregate economy, army distribution and battle statistics."""

import query
import ranking


def _median(values):
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return 0
    if count % 2 == 1:
        return ordered[count // 2]
    left = ordered[count // 2 - 1]
    right = ordered[count // 2]
    return (left + right) // 2


def totals(store):
    values = {"gold": 0, "food": 0, "wood": 0, "army": 0}
    alive = 0
    for kid in store.all_ids():
        kingdom = store.get(kid)
        if not kingdom.alive:
            continue
        alive += 1
        for key in values:
            values[key] += getattr(kingdom, key)
    return alive, values


def stats(store, undo_depth=0, undo_total=0):
    alive, values = totals(store)
    armies = [store.get(kid).army for kid in store.alive_ids()]
    mean_army = values["army"] // alive if alive > 0 else 0
    median_army = _median(armies)
    strongest = query.richest(store, "army")
    strongest_id = strongest[1] if strongest is not None else "-"
    top = ranking.leader(store)
    leader_id = top.id if top is not None else "-"
    head = "STATS kingdoms=%d alive=%d gold=%d food=%d wood=%d army=%d" % (
        len(store.all_ids()), alive, values["gold"], values["food"],
        values["wood"], values["army"])
    head += " mean_army=%d median_army=%d battles=%d conquests=%d" % (
        mean_army, median_army, store.battles, store.conquests)
    head += " strongest=%s tick=%d" % (strongest_id, store.tick)
    head += " undo=%d recorded=%d leader=%s" % (undo_depth, undo_total, leader_id)
    lines = [head]
    counts = query.terrain_counts(store)
    for name in sorted(counts):
        lines.append("TERRAIN %s %d" % (name, counts[name]))
    return "\n".join(lines)
