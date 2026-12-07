"""Aggregate statistics over the car registry and race outcomes."""

DASH = "-"


def do_stats(state, args):
    if len(args) != 0:
        return ["ERR SYNTAX"]
    cars = state["cars"]
    finished = 0
    sum_best = 0
    min_best = 0
    max_best = 0
    nitro_total = 0
    best_id = DASH
    max_wins = 0
    leader_id = DASH
    for car in cars:
        nitro_total += car["nitro"]
        wins = car["wins"]
        if wins > max_wins:
            max_wins = wins
            leader_id = car["id"]
        elif wins == max_wins and wins > 0:
            if car["id"] < leader_id:
                leader_id = car["id"]
        best = car["best"]
        if best <= 0:
            continue
        finished += 1
        sum_best += best
        if finished == 1:
            min_best = best
            max_best = best
            best_id = car["id"]
            continue
        if best < min_best:
            min_best = best
            best_id = car["id"]
        elif best == min_best and car["id"] < best_id:
            best_id = car["id"]
        if best > max_best:
            max_best = best
    if finished > 0:
        average = sum_best // finished
        spread = max_best - min_best
    else:
        average = 0
        spread = 0
    line = "STATS CARS=%d RACES=%d FINISHED=%d BEST=%s BESTTIME=%d AVG=%d SPREAD=%d NITRO=%d LEADER=%s" % (
        len(cars),
        state["races_done"],
        finished,
        best_id,
        min_best,
        average,
        spread,
        nitro_total,
        leader_id,
    )
    return [line]
