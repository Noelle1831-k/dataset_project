"""Integer-only aggregate statistics for challenge playtests."""

from parser import ParseError


def collect_totals(challenge):
    total_score = 0
    total_spend = 0
    valid_count = 0
    best = 0
    worst = 0
    for index, pid in enumerate(challenge["play_order"]):
        play = challenge["plays"][pid]
        total_score += play["total"]
        total_spend += play["spend"]
        if play["valid"] == 1:
            valid_count += 1
        if index == 0 or play["total"] > best:
            best = play["total"]
        if index == 0 or play["total"] < worst:
            worst = play["total"]
    return total_score, total_spend, valid_count, best, worst


def stats_lines(challenge):
    plays = len(challenge["play_order"])
    totals = collect_totals(challenge)
    total_score, total_spend, valid_count, best, worst = totals
    if plays == 0:
        avg_total = 0
        avg_spend = 0
    else:
        avg_total = total_score // plays
        avg_spend = total_spend // plays
    required_count = 0
    for mid in challenge["mission_order"]:
        required_count += challenge["missions"][mid]["required"]
    line = "STATS %s %d %d %d %d %d %d %d %d" % (
        challenge["id"], plays, valid_count, avg_total, avg_spend, best, worst,
        len(challenge["mission_order"]), required_count)
    return [line]
