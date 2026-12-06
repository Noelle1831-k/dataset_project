"""Clip listing, predicate filtering and line formatting."""

import ranking
from parser import (
    ERR_ARG,
    ERR_RANGE,
    ERR_SYNTAX,
    is_instrument,
    parse_bounded,
)
from store import track_score


def format_track(tr):
    flag = "1" if tr["muted"] else "0"
    return (
        "TRACK "
        + tr["id"]
        + " "
        + tr["instrument"]
        + " "
        + str(tr["tempo"])
        + " "
        + str(tr["start"])
        + " "
        + str(tr["duration"])
        + " "
        + str(tr["volume"])
        + " "
        + flag
    )


def parse_list_args(tokens):
    instrument = None
    sort_key = "id"
    limit = -1
    if len(tokens) >= 2 and tokens[1] != "*":
        if not is_instrument(tokens[1]):
            return ERR_ARG, None, None, None
        instrument = tokens[1].lower()
    if len(tokens) >= 3:
        key = tokens[2].lower()
        if key not in ("id", "tempo", "duration", "score"):
            return ERR_ARG, None, None, None
        sort_key = key
    if len(tokens) >= 4:
        limit = parse_bounded(tokens[3], 0, 1000)
        if limit is None:
            return ERR_RANGE, None, None, None
    if len(tokens) > 4:
        return ERR_SYNTAX, None, None, None
    return None, instrument, sort_key, limit


def filter_tracks(store, instrument):
    rows = []
    for tr in store.all():
        if instrument is not None and tr["instrument"] != instrument:
            continue
        rows.append(tr)
    return rows


def do_list(store, tokens):
    err, instrument, sort_key, limit = parse_list_args(tokens)
    if err is not None:
        return ["ERR " + err]
    rows = filter_tracks(store, instrument)
    ordered = ranking.order(rows, sort_key, False)
    if limit >= 0 and limit < len(ordered):
        ordered = ordered[:limit]
    out = []
    for tr in ordered:
        out.append(format_track(tr))
    out.append("COUNT " + str(len(ordered)))
    return out


def do_mix(rows):
    lanes, span = ranking.pack_lanes(rows)
    out = []
    lane_index = 0
    for lane in lanes:
        for tr in lane["rows"]:
            end = tr["start"] + tr["duration"]
            out.append(
                "LANE "
                + str(lane_index)
                + " "
                + tr["id"]
                + " "
                + str(tr["start"])
                + " "
                + str(end)
            )
        lane_index += 1
    out.append("LANES " + str(len(lanes)))
    out.append("SPAN " + str(span))
    return out


def total_score(rows):
    total = 0
    for tr in rows:
        total += track_score(tr)
    return total
