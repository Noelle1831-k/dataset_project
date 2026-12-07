"""Aggregate statistics over the stored roll set."""

import parser
import ranking


def median_of(values):
    """Integer median: middle value, or floored mean of the two middles."""
    arr = sorted(values)
    n = len(arr)
    if n == 0:
        return 0
    if n % 2 == 1:
        return arr[n // 2]
    return (arr[n // 2 - 1] + arr[n // 2]) // 2


def best_roll(rolls):
    """Highest ordered roll record, or None for an empty set."""
    if len(rolls) == 0:
        return None
    best = rolls[0]
    for rec in rolls[1:]:
        if ranking.better(rec, best):
            best = rec
    return best


def run_stats(st, toks):
    if not st["ready"]:
        return parser.fail("E_STATE")
    if len(toks) != 1:
        return parser.fail("E_ARGS")
    rolls = st["rolls"]
    count = len(rolls)
    dice_total = 0
    sum_total = 0
    sum_score = 0
    for rec in rolls:
        dice_total += len(rec["dice"])
        sum_total += rec["total"]
        sum_score += rec["score"]
    mean = 0 if count == 0 else sum_total // count
    med = median_of([rec["total"] for rec in rolls])
    top = best_roll(rolls)
    best_id = 0 if top is None else top["id"]
    max_total = 0 if top is None else top["total"]
    min_total = 0
    if count > 0:
        min_total = rolls[0]["total"]
        for rec in rolls:
            if rec["total"] < min_total:
                min_total = rec["total"]
    return ("STATS rolls=%d dice=%d sum=%d mean=%d median=%d max=%d min=%d "
            "score=%d best=%d undos=%d dice_count=%d sides=%d next=%d"
            % (count, dice_total, sum_total, mean, med, max_total, min_total,
               sum_score, best_id, st["undos"], st["dice"], st["sides"],
               st["next_id"]))
