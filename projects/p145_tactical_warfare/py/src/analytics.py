"""Aggregate statistics and integer-only report formatting."""

from store import INF, CAV, ART


def aggregate(bf):
    alive = 0
    allies = 0
    enemies = 0
    hp_total = 0
    atk_total = 0
    for unit in bf.live():
        alive += 1
        hp_total += unit.hp
        atk_total += unit.atk
        if unit.side == 0:
            allies += 1
        else:
            enemies += 1
    hp_avg = 0
    if alive > 0:
        hp_avg = hp_total // alive
    atk_avg = 0
    if alive > 0:
        atk_avg = atk_total // alive
    return {
        "alive": alive,
        "allies": allies,
        "enemies": enemies,
        "hp_total": hp_total,
        "hp_avg": hp_avg,
        "atk_total": atk_total,
        "atk_avg": atk_avg,
        "kills": bf.kills,
        "tick": bf.tick,
    }


def kind_histogram(bf):
    hist = [0, 0, 0]
    for unit in bf.live():
        if unit.kind == INF:
            hist[0] += 1
        elif unit.kind == CAV:
            hist[1] += 1
        elif unit.kind == ART:
            hist[2] += 1
    return hist


def stats(bf):
    agg = aggregate(bf)
    lines = []
    lines.append("STATS alive=%d allies=%d enemies=%d hp_total=%d hp_avg=%d" % (
        agg["alive"], agg["allies"], agg["enemies"],
        agg["hp_total"], agg["hp_avg"]))
    hist = kind_histogram(bf)
    lines.append("KINDS inf=%d cav=%d art=%d kills=%d tick=%d" % (
        hist[0], hist[1], hist[2], agg["kills"], agg["tick"]))
    lines.append("END 2")
    return lines


def median_hp(bf):
    values = []
    for unit in bf.live():
        values.append(unit.hp)
    if not values:
        return 0
    values.sort()
    n = len(values)
    if n % 2 == 1:
        return values[n // 2]
    return (values[n // 2 - 1] + values[n // 2]) // 2


def summary_line(bf):
    agg = aggregate(bf)
    return "SUMMARY units=%d kills=%d tick=%d med_hp=%d" % (
        agg["alive"], agg["kills"], agg["tick"], median_hp(bf))
