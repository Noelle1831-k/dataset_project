"""Aggregate statistics: totals, integer mean/median, extremes and histograms."""

from parser import terrain_name
from query import census


def terrain_histogram(game):
    counts = [0, 0, 0, 0, 0]
    troops = [0, 0, 0, 0, 0]
    for terr in game.territories:
        code = terr.terrain
        if code < 0 or code > 4:
            code = 0
        counts[code] += 1
        troops[code] += terr.troops
    return counts, troops


def median_of(values):
    if len(values) == 0:
        return 0
    ordered = sorted(values)
    return ordered[(len(ordered) - 1) // 2]


def stats(game, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    if not game.ready:
        return ["ERR INIT"]
    owned, neutral, water = census(game)
    values = [terr.troops for terr in game.territories]
    total = 0
    low = values[0]
    high = values[0]
    for value in values:
        total += value
        if value < low:
            low = value
        if value > high:
            high = value
    average = total // len(values)
    median = median_of(values)
    gold = 0
    for emp in game.empires:
        gold += emp.gold
    counts, troop_sums = terrain_histogram(game)
    line = ("STATS terr=%d owned=%d neutral=%d water=%d troops=%d avg=%d median=%d min=%d max=%d gold=%d"
            % (game.count, owned, neutral, water, total, average, median, low, high, gold))
    lines = [line]
    for code in range(5):
        lines.append("TERRAIN %s %d %d" % (terrain_name(code), counts[code], troop_sums[code]))
    return lines

