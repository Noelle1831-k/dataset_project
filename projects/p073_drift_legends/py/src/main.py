"""Command router and stdin -> stdout execution loop."""

import sys

import analytics
import history
import mutations
import parser
import query
import ranking
import store


def do_init(app, args):
    if len(args) != 3:
        return "ERR ARG_COUNT"
    fuel = parser.parse_int(args[2])
    if fuel is None:
        return "ERR ARG_TYPE"
    if app["session"] is not None:
        return "ERR SESSION_ACTIVE"
    car = store.find_car(args[0])
    if car is None:
        return "ERR UNKNOWN_CAR"
    track = store.find_track(args[1])
    if track is None:
        return "ERR UNKNOWN_TRACK"
    if not parser.in_range(fuel, 40, 200):
        return "ERR FUEL_RANGE"
    app["session"] = store.new_session(car, track, fuel)
    return "INIT %s %s fuel=%d" % (car["id"], track["id"], fuel)


def do_setup(app, args):
    if len(args) != 3:
        return "ERR ARG_COUNT"
    values = parser.parse_ints(args)
    if values is None:
        return "ERR ARG_TYPE"
    session = app["session"]
    if session is None:
        return "ERR NO_SESSION"
    code, info = mutations.apply_setup(session, values[0], values[1], values[2])
    if code is not None:
        return "ERR " + code
    return "SETUP grip=%d power=%d weight=%d" % (info["grip"], info["power"], info["weight"])


def do_drift(app, args):
    if len(args) != 3:
        return "ERR ARG_COUNT"
    values = parser.parse_ints(args)
    if values is None:
        return "ERR ARG_TYPE"
    session = app["session"]
    if session is None:
        return "ERR NO_SESSION"
    car = store.find_car(session["car"])
    track = store.find_track(session["track"])
    corner = session["corner_index"]
    code, info = mutations.apply_drift(session, car, track, values[0], values[1], values[2])
    if code is not None:
        return "ERR " + code
    return "DRIFT score=%d total=%d combo=%d fuel=%d corner=%d" % (
        info["gain"],
        session["score"],
        info["combo"],
        session["fuel"],
        corner,
    )


def do_undo(app, args):
    if len(args) != 0:
        return "ERR ARG_COUNT"
    session = app["session"]
    if session is None:
        return "ERR NO_SESSION"
    record = history.undo(session)
    if record is None:
        return "ERR NO_HISTORY"
    return "UNDO %s score=%d combo=%d fuel=%d" % (
        record["kind"],
        session["score"],
        session["combo"],
        session["fuel"],
    )


def do_finish(app, args):
    if len(args) != 0:
        return "ERR ARG_COUNT"
    session = app["session"]
    if session is None:
        return "ERR NO_SESSION"
    car = store.find_car(session["car"])
    track = store.find_track(session["track"])
    code, entry = mutations.finish_run(session, app["garage"], car, track)
    if code is not None:
        return "ERR " + code
    app["session"] = None
    return "FINISH run=%d score=%d drifts=%d combo=%d" % (
        entry["run_id"],
        entry["score"],
        entry["drifts"],
        entry["max_combo"],
    )


def do_drop(app, args):
    if len(args) != 1:
        return "ERR ARG_COUNT"
    run_id = parser.parse_int(args[0])
    if run_id is None:
        return "ERR ARG_TYPE"
    run = app["garage"].drop(run_id)
    if run is None:
        return "ERR UNKNOWN_RUN"
    return "DROP run=%d score=%d" % (run["run_id"], run["score"])


def do_state(app, args):
    if len(args) != 0:
        return "ERR ARG_COUNT"
    session = app["session"]
    if session is None:
        return "STATE none"
    track = store.find_track(session["track"])
    return query.format_state(session, track)


def do_rank(app, args):
    if len(args) < 1 or len(args) > 2:
        return ["ERR ARG_COUNT"]
    limit = parser.parse_int(args[0])
    if limit is None:
        return ["ERR ARG_TYPE"]
    if limit < 1 or limit > 1000:
        return ["ERR K_RANGE"]
    car_id = None
    if len(args) == 2:
        car = store.find_car(args[1])
        if car is None:
            return ["ERR UNKNOWN_CAR"]
        car_id = car["id"]
    runs = query.filter_runs(app["garage"].runs, car_id)
    return ranking.format_rank(ranking.rank_runs(runs, limit))


def do_stats(app, args):
    if len(args) != 0:
        return "ERR ARG_COUNT"
    return analytics.format_stats(analytics.compute_stats(app["garage"].runs))


def route(app, cmd, args):
    if cmd == "QUIT":
        return None
    if cmd == "INIT":
        return [do_init(app, args)]
    if cmd == "SETUP":
        return [do_setup(app, args)]
    if cmd == "DRIFT":
        return [do_drift(app, args)]
    if cmd == "UNDO":
        return [do_undo(app, args)]
    if cmd == "FINISH":
        return [do_finish(app, args)]
    if cmd == "DROP":
        return [do_drop(app, args)]
    if cmd == "STATE":
        return [do_state(app, args)]
    if cmd == "RANK":
        return do_rank(app, args)
    if cmd == "STATS":
        return [do_stats(app, args)]
    return ["ERR UNKNOWN_CMD"]


def main():
    app = {"session": None, "garage": store.Garage()}
    for raw in sys.stdin:
        tokens = parser.tokenize(raw)
        if not tokens:
            continue
        lines = route(app, tokens[0], tokens[1:])
        if lines is None:
            break
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
