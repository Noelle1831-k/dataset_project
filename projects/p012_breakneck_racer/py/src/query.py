"""Read-only listing, scan and predicate query handlers."""

import ranking
import parser


def format_cars(store):
    """List every registered car sorted by identifier."""
    entries = store.sorted_cars()
    if not entries:
        return "CARS 0"
    parts = ["CARS", str(len(entries))]
    for car in entries:
        parts.append("%s:%d:%d" % (car.cid, car.speed, car.handling))
    return " ".join(parts)


def format_tracks(store):
    """List every registered track sorted by identifier."""
    entries = store.sorted_tracks()
    if not entries:
        return "TRACKS 0"
    parts = ["TRACKS", str(len(entries))]
    for track in entries:
        parts.append("%s:%d:%d" % (track.tid, track.length, track.grip))
    return " ".join(parts)


def format_race(race):
    """Render the full mutable snapshot of one race."""
    parts = ["RACE", race.rid, str(race.tick), race.track, str(len(race.cars))]
    for rc in race.cars:
        flag = 1 if rc.finished else 0
        parts.append("%s:%d:%d:%d" % (rc.cid, rc.progress, rc.damage, flag))
    return " ".join(parts)


def format_best(race, k):
    """Render a top-K board ordered by progress, damage and id."""
    board = ranking.top_k(race, k)
    parts = ["BEST", str(len(board))]
    for rc in board:
        parts.append("%s:%d" % (rc.cid, rc.progress))
    return " ".join(parts)


def handle_query(store, tokens):
    """Dispatch a QUERY subcommand and return the output line."""
    if not tokens:
        return "ERR ARG"
    kind = tokens[0].upper()
    if kind == "CARS":
        if len(tokens) != 1:
            return "ERR ARG"
        return format_cars(store)
    if kind == "TRACKS":
        if len(tokens) != 1:
            return "ERR ARG"
        return format_tracks(store)
    if kind == "RACE":
        if len(tokens) != 2:
            return "ERR ARG"
        race = store.races.get(tokens[1])
        if race is None:
            return "ERR NOENT"
        return format_race(race)
    if kind == "LEADER":
        if len(tokens) != 2:
            return "ERR ARG"
        race = store.races.get(tokens[1])
        if race is None:
            return "ERR NOENT"
        leader, progress = ranking.leader_pair(race)
        if leader is None:
            return "ERR STATE"
        return "LEADER %s %d" % (leader, progress)
    if kind == "BEST":
        if len(tokens) != 3:
            return "ERR ARG"
        race = store.races.get(tokens[1])
        if race is None:
            return "ERR NOENT"
        k = parser.to_int(tokens[2])
        if k is None:
            return "ERR ARG"
        if k < 1 or k > 8:
            return "ERR ARG"
        return format_best(race, k)
    return "ERR ARG"
