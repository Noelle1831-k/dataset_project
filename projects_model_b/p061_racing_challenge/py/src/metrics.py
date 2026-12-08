"""Aggregate progress statistics and canonical report formatting."""

from domain import TRACKS, VEHICLES
from lexer import parse_choice, reject_extra


def _median(values):
    """Return the lower-middle integer median for even-sized samples."""
    ordered = sorted(values)
    size = len(ordered)
    if size == 0:
        return 0
    if size % 2 == 1:
        return ordered[size // 2]
    return (ordered[size // 2 - 1] + ordered[size // 2]) // 2


def report(registry, params, tick):
    """Build a one-line aggregate report for an optional track/vehicle scope."""
    reject_extra(params, ("track", "vehicle"))
    track = parse_choice(params["track"], TRACKS) if "track" in params else None
    vehicle = parse_choice(params["vehicle"], VEHICLES) if "vehicle" in params else None
    scope = []
    for racer in registry.values():
        if track is not None and racer.track != track:
            continue
        if vehicle is not None and racer.vehicle != vehicle:
            continue
        scope.append(racer)
    total = 0
    active = 0
    finished = 0
    for racer in scope:
        total += racer.progress
        if racer.status == "active":
            active += 1
        else:
            finished += 1
    count = len(scope)
    average = total // count if count else 0
    best_id = "-"
    best_progress = 0
    if scope:
        best = min(scope, key=lambda racer: (-racer.progress, racer.racer_id))
        best_id = best.racer_id
        best_progress = best.progress
    median = _median([racer.progress for racer in scope])
    return [
        "REPORT racers={} active={} finished={} avg_progress={} median_progress={} "
        "best_id={} best_progress={} ticks={}".format(
            count, active, finished, average, median, best_id, best_progress, tick
        )
    ]
