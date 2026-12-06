"""Aggregate empire statistics with integer means and median."""

import parser


def stats(store, tokens):
    if len(tokens) != 1:
        print("ERR SYNTAX")
        return
    count = len(store.items)
    if count == 0:
        print("OK STATS 0 0 0 0 0 0 0 0")
        return
    total_power = 0
    total_loyalty = 0
    total_score = 0
    values = []
    for item in store.items:
        total_power += item.power
        total_loyalty += item.loyalty
        total_score += parser.territory_score(item.power, item.loyalty, item.terrain)
        values.append(item.power)
    values.sort()
    middle = count // 2
    if count % 2 == 1:
        median = values[middle]
    else:
        median = (values[middle - 1] + values[middle]) // 2
    highest = values[-1]
    lowest = values[0]
    average_power = total_power // count
    average_loyalty = total_loyalty // count
    print("OK STATS", count, total_power, average_power, median,
          highest, lowest, average_loyalty, total_score)
