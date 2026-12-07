"""Aggregate statistics and deterministic report formatting."""

import store


def insertion_sorted(values):
    data = list(values)
    i = 1
    while i < len(data):
        key = data[i]
        j = i - 1
        while j >= 0 and data[j] > key:
            data[j + 1] = data[j]
            j -= 1
        data[j + 1] = key
        i += 1
    return data


def median_power(units):
    total = len(units)
    if total == 0:
        return 0
    powers = insertion_sorted([unit["power"] for unit in units])
    mid = total // 2
    if total % 2 == 1:
        return powers[mid]
    return (powers[mid - 1] + powers[mid]) // 2


def top_sector(world):
    best = 0
    best_count = 0
    sector = 1
    while sector <= world["sectors"]:
        count = 0
        for unit in world["units"]:
            if unit["sector"] == sector:
                count += 1
        if count > best_count:
            best_count = count
            best = sector
        sector += 1
    return best


def stats(world, tokens):
    if len(tokens) != 1:
        return ["ERR ARGS"]
    units = world["units"]
    total = len(units)
    active = store.count_status(world, store.ACTIVE)
    defeated = store.count_status(world, store.DEFEATED)
    power_total = 0
    for unit in units:
        power_total += unit["power"]
    mean = power_total // total if total > 0 else 0
    median = median_power(units)
    used = store.distinct_sectors(world)
    line = "STATS units=%d active=%d defeated=%d power_total=%d power_mean=%d power_median=%d supply_used=%d supply_left=%d sectors_used=%d top_sector=%d" % (
        total, active, defeated, power_total, mean, median,
        world["supply_total"] - world["supply_left"], world["supply_left"],
        used, top_sector(world),
    )
    return [line]
