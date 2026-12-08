"""Predicate filtering, stable multi-key sorting, and leaderboards."""
from domain import instrument_value, pitch_bounds, style_value, track_beats, track_velocity
from lexer import LexError, parse_int


def average_duration_bp(track):
    """Average note duration in basis points of one beat."""
    if not track.notes:
        return 0
    return track_beats(track) * 10000 // len(track.notes)


def velocity_average(track):
    if not track.notes:
        return 0
    return track_velocity(track) // len(track.notes)


def query(args, tracks):
    """Filter tracks and return a deterministic descending/ascending page."""
    style = style_value(args["style"]) if "style" in args else None
    instrument = instrument_value(args["instrument"]) if "instrument" in args else None
    minimum = parse_int(args, "min_notes", False, 0, 0, 64)
    maximum = parse_int(args, "max_notes", False, 64, 0, 64)
    limit = parse_int(args, "limit", False, 10, 1, 50)
    sort_key = args.get("sort", "id")
    order = args.get("order", "asc")
    if sort_key not in ("id", "notes", "beats", "avgdur") or order not in ("asc", "desc"):
        raise LexError("ARG")
    selected = []
    for track in tracks:
        if style is not None and track.style != style:
            continue
        if instrument is not None and track.instrument != instrument:
            continue
        if len(track.notes) < minimum or len(track.notes) > maximum:
            continue
        selected.append(track)
    selected.sort(key=lambda item: item.ident)
    if sort_key != "id":
        descending = order == "desc"
        if sort_key == "notes":
            selected.sort(key=lambda item: len(item.notes), reverse=descending)
        elif sort_key == "beats":
            selected.sort(key=track_beats, reverse=descending)
        else:
            selected.sort(key=average_duration_bp, reverse=descending)
    page = selected[:limit]
    lines = ["OK QUERY count={}".format(len(page))]
    for track in page:
        low, high = pitch_bounds(track)
        notes = len(track.notes)
        lines.append("TRACK id={} style={} instrument={} tempo={} notes={} beats={} avgdur_bp={} low={} high={} velavg={}".format(
            track.ident, track.style, track.instrument, track.tempo, notes,
            track_beats(track), average_duration_bp(track), low, high,
            velocity_average(track)))
    return lines


def leaderboard(args, tracks):
    """Rank tracks by one exact integer metric, id ascending on ties."""
    metric = args.get("metric")
    if metric not in ("beats", "notes", "avgdur", "velocity"):
        raise LexError("ARG")
    style = style_value(args["style"]) if "style" in args else None
    limit = parse_int(args, "limit", False, 3, 1, 20)
    rows = []
    for track in tracks:
        if style is not None and track.style != style:
            continue
        if metric == "beats":
            value = track_beats(track)
        elif metric == "notes":
            value = len(track.notes)
        elif metric == "avgdur":
            value = average_duration_bp(track)
        else:
            value = track_velocity(track)
        rows.append((track.ident, value))
    rows.sort(key=lambda pair: (-pair[1], pair[0]))
    page = rows[:limit]
    lines = ["OK LEADERBOARD count={}".format(len(page))]
    for index, (ident, value) in enumerate(page, 1):
        lines.append("RANK rank={} id={} metric={} value={}".format(
            index, ident, metric, value))
    return lines
