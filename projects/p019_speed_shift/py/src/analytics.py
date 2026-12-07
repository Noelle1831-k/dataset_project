"""Aggregate statistics and full state reporting."""

from parser import CliError
import store


def median(values):
    """Integer median: the lower middle for even counts, floored mean."""
    if not values:
        return 0
    ordered = sorted(values)
    n = len(ordered)
    if n % 2 == 1:
        return ordered[n // 2]
    low = ordered[n // 2 - 1]
    high = ordered[n // 2]
    return (low + high) // 2


def stats_command(engine, tokens):
    """STATS -> one-line summary of archive, garage and wear."""
    if len(tokens) > 1:
        raise CliError("EXTRA_ARGS")
    races = engine["races"]
    n = len(races)
    total_time = 0
    total_score = 0
    total_wear = 0
    best = 0
    times = []
    for race in races:
        total_time += race["time"]
        total_score += race["score"]
        total_wear += race["wear"]
        times.append(race["time"])
        if race["score"] > best:
            best = race["score"]
    if n > 0:
        mean_time = total_time // n
        mean_score = total_score // n
    else:
        mean_time = 0
        mean_score = 0
    return [
        "STATS races="
        + str(n)
        + " cars="
        + str(len(engine["cars"]))
        + " tracks="
        + str(len(engine["tracks"]))
        + " total_time="
        + str(total_time)
        + " mean_time="
        + str(mean_time)
        + " median_time="
        + str(median(times))
        + " best_score="
        + str(best)
        + " mean_score="
        + str(mean_score)
        + " wear="
        + str(total_wear)
    ]


def state_command(engine, tokens):
    """STATE -> header followed by one line per car and per track."""
    if len(tokens) > 1:
        raise CliError("EXTRA_ARGS")
    lines = [
        "STATE cars="
        + str(len(engine["cars"]))
        + " tracks="
        + str(len(engine["tracks"]))
        + " races="
        + str(len(engine["races"]))
    ]
    for car in engine["cars"]:
        lines.append(
            "CAR "
            + car["id"]
            + " "
            + str(car["top"])
            + " "
            + str(car["accel"])
            + " "
            + str(car["handling"])
            + " races="
            + str(car["races"])
            + " best="
            + str(car["best"])
            + " wear="
            + str(car["wear"])
        )
    for track in engine["tracks"]:
        lines.append(
            "TRACK "
            + track["id"]
            + " "
            + str(track["length"])
            + " "
            + str(track["corners"])
            + " runs="
            + str(track["runs"])
        )
    return lines
