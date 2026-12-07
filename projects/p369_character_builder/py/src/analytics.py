"""Aggregate statistics, derived score formulas and report formatting."""


def attr_mod(value):
    """Symmetric integer ability modifier using bias instead of float math."""
    return (value - 10 + 1000) // 2 - 500


def char_score(ch):
    """Weighted build score combining level, modifiers and equipment."""
    base = ch.level * 100
    base += attr_mod(ch.str) * 7
    base += attr_mod(ch.dex) * 5
    base += attr_mod(ch.int) * 6
    base += attr_mod(ch.vit) * 8
    base += ch.equip_count() * 15
    return base


def char_power(ch):
    """Raw combat power independent of the ranking score weights."""
    total = ch.str + ch.dex + ch.int + ch.vit
    return total * 2 + ch.level * 3 + ch.equip_count() * 11


def spent_points(ch):
    """Points invested into levels beyond the starting level one."""
    return (ch.level - 1) * 3


def aggregate(store):
    """Compute count, score totals/extremes, power total and spent points."""
    count = store.count()
    total_score = 0
    total_power = 0
    spent = 0
    max_score = 0
    min_score = 0
    first = True
    for ch in store.scan():
        score = char_score(ch)
        total_score += score
        total_power += char_power(ch)
        spent += spent_points(ch)
        if first:
            max_score = score
            min_score = score
            first = False
        else:
            if score > max_score:
                max_score = score
            if score < min_score:
                min_score = score
    return (count, total_score, total_power, spent, max_score, min_score)


def cmd_stats(store, out):
    """Emit the STATS line with an integer floor mean for empty-safe output."""
    count, total_score, total_power, spent, max_score, min_score = aggregate(store)
    if count == 0:
        mean = 0
        max_score = 0
        min_score = 0
    else:
        mean = total_score // count
    out.append("STATS " + str(count) + " " + str(total_score) + " "
               + str(mean) + " " + str(max_score) + " " + str(min_score) + " "
               + str(total_power) + " " + str(spent))
    return True
