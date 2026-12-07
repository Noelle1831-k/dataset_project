"""Filtering and listing queries over the stored race archive."""

from parser import CliError, require_id, parse_int
import store


def order_key(race):
    """Stable listing order: faster races first, then creation order."""
    return (race["time"], race["seq"])


def collect(engine, track_id, min_score):
    """Return the races on a track whose score meets the threshold."""
    rows = []
    for race in engine["races"]:
        if race["track"] != track_id:
            continue
        if race["score"] < min_score:
            continue
        rows.append(race)
    rows.sort(key=order_key)
    return rows


def format_row(race):
    """One tab-free, space separated archive row."""
    return (
        race["id"]
        + " "
        + race["car"]
        + " "
        + race["track"]
        + " "
        + str(race["time"])
        + " "
        + str(race["score"])
        + " "
        + str(len(race["gears"]))
    )


def list_command(engine, tokens):
    """LIST <track> [min_score] -> count header plus archive rows."""
    if len(tokens) < 3:
        raise CliError("BAD_ARG")
    if len(tokens) > 4:
        raise CliError("EXTRA_ARGS")
    track_id = require_id(tokens[1], "BAD_ID")
    if store.find_track(engine, track_id) is None:
        raise CliError("NO_TRACK")
    if len(tokens) == 4:
        min_score = parse_int(tokens[3], 0, 1000000, "BAD_ARG")
    else:
        min_score = 0
    rows = collect(engine, track_id, min_score)
    lines = ["LIST " + str(len(rows))]
    for race in rows:
        lines.append(format_row(race))
    return lines
