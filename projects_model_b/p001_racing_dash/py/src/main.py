"""Racing Dash command router and stdin/stdout loop."""

import sys

from lexer import decode_line, parse_int, valid_id, valid_name
from metrics import format_standings, format_state, format_stats
from ops import OperationEngine
from search import leaderboard, status_choices, laps_of


COMMANDS = {"INIT", "REGISTER", "GRID", "STEP", "ATTACK", "UNDO", "REPORT"}


def check_keys(args, allowed):
    """Reject any argument outside a command's accepted vocabulary."""
    for key in args:
        if key not in allowed:
            return "BAD_ARG"
    return None


def require(args, keys):
    """Require every named argument to be present."""
    for key in keys:
        if key not in args:
            return "MISSING_ARG"
    return None


def handle_report(engine, args):
    """Dispatch the three report views with view-specific validation."""
    view = args.get("view", "state")
    if view == "state":
        error = check_keys(args, {"view"})
        if error:
            return "ERR " + error
        return format_state(engine.race, engine.registry, engine.journal.size())
    if view == "stats":
        error = check_keys(args, {"view"})
        if error:
            return "ERR " + error
        cars = engine.registry.all_cars()
        if not cars:
            return "ERR NO_CARS"
        return format_stats(cars)
    if view != "standings":
        return "ERR BAD_ARG"
    error = check_keys(args, {"view", "status", "min_energy", "sort", "top"})
    if error:
        return "ERR " + error
    status = args.get("status")
    if status is not None:
        status = status.upper()
        if status not in status_choices():
            return "ERR BAD_ARG"
    min_energy = parse_int(args.get("min_energy", "0"), 0, 100)
    top_k = parse_int(args.get("top", "20"), 1, 20)
    sort_mode = args.get("sort", "total").lower()
    if min_energy is None or top_k is None:
        return "ERR BAD_ARG"
    if sort_mode not in {"total", "energy", "laps", "name"}:
        return "ERR BAD_ARG"
    ranked = leaderboard(engine.registry.all_cars(), status, min_energy,
                         sort_mode, top_k)
    return format_standings(ranked, top_k)


def dispatch(engine, command, args):
    """Validate and execute one non-empty command line."""
    if command not in COMMANDS:
        return "ERR UNKNOWN_COMMAND"
    if command == "INIT":
        if check_keys(args, {"track", "laps"}) or require(args, {"track", "laps"}):
            return "ERR MISSING_ARG" if require(args, {"track", "laps"}) else "ERR BAD_ARG"
        track = valid_name(args["track"], 1, 16)
        laps = parse_int(args["laps"], 1, 9)
        if track is None or laps is None:
            return "ERR BAD_ARG"
        if engine.race.initialized:
            return "ERR ALREADY_INIT"
        return engine.init_race(track, laps)
    if command == "REGISTER":
        if check_keys(args, {"car", "name", "power", "grip"}):
            return "ERR BAD_ARG"
        if require(args, {"car", "name", "power", "grip"}):
            return "ERR MISSING_ARG"
        car_id = valid_id(args["car"])
        name = valid_name(args["name"])
        power = parse_int(args["power"], 40, 100)
        grip = parse_int(args["grip"], 20, 90)
        if car_id is None or name is None or power is None or grip is None:
            return "ERR BAD_ARG"
        return engine.register(car_id, name, power, grip)
    if command == "GRID":
        if check_keys(args, {"car", "lane"}):
            return "ERR BAD_ARG"
        if require(args, {"car", "lane"}):
            return "ERR MISSING_ARG"
        car_id = valid_id(args["car"])
        lane = parse_int(args["lane"], 1, 4)
        if car_id is None or lane is None:
            return "ERR BAD_ARG"
        return engine.grid(car_id, lane)
    if command == "STEP":
        if check_keys(args, {"n"}):
            return "ERR BAD_ARG"
        if require(args, {"n"}):
            return "ERR MISSING_ARG"
        ticks = parse_int(args["n"], 1, 50)
        if ticks is None:
            return "ERR BAD_ARG"
        return engine.step(ticks)
    if command == "ATTACK":
        if check_keys(args, {"car", "target"}):
            return "ERR BAD_ARG"
        if require(args, {"car", "target"}):
            return "ERR MISSING_ARG"
        attacker = valid_id(args["car"])
        target = valid_id(args["target"])
        if attacker is None or target is None:
            return "ERR BAD_ARG"
        return engine.attack(attacker, target)
    if command == "UNDO":
        if check_keys(args, {"n"}):
            return "ERR BAD_ARG"
        steps = parse_int(args.get("n", "1"), 1, 20)
        if steps is None:
            return "ERR BAD_ARG"
        return engine.undo(steps)
    return handle_report(engine, args)


def main():
    """Consume protocol lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for line in sys.stdin:
        command, args, error = decode_line(line)
        if command is None:
            continue
        if error is not None:
            print("ERR " + error)
            continue
        if command in {"EXIT", "QUIT"}:
            break
        print(dispatch(engine, command, args))
    return 0


if __name__ == "__main__":
    sys.exit(main())
