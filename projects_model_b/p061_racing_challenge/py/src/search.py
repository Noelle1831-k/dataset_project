"""Predicate filtering, deterministic ranking, and top-K projection."""

from domain import STATUSES, TRACKS, VEHICLES, racer_line
from lexer import parse_choice, parse_int, reject_extra


def _rank_key(racer):
    """Finished racers lead; ties use finish time then identifier."""
    if racer.status == "finished":
        return (0, racer.finish_tick, racer.racer_id)
    return (1, -racer.progress, racer.racer_id)


def leaderboard(registry, params):
    """Filter, sort, and render up to top ranked racers."""
    reject_extra(params, ("track", "vehicle", "status", "top"))
    track = parse_choice(params["track"], TRACKS) if "track" in params else None
    vehicle = parse_choice(params["vehicle"], VEHICLES) if "vehicle" in params else None
    status = parse_choice(params["status"], STATUSES) if "status" in params else None
    top = parse_int(params.get("top", "10"), 1, 100)
    selected = []
    for racer in registry.values():
        if track is not None and racer.track != track:
            continue
        if vehicle is not None and racer.vehicle != vehicle:
            continue
        if status is not None and racer.status != status:
            continue
        selected.append(racer)
    selected.sort(key=_rank_key)
    shown = selected[:top]
    lines = [f"LEADERBOARD count={len(shown)}"]
    for index, racer in enumerate(shown, start=1):
        lines.append(f"RANK={index} {racer_line(racer)}")
    return lines
