"""City Sprint stdin/stdout command router."""

import sys

from domain import CARS, STATUSES, WEATHERS
from journal import JournalLog
from lexer import ParseError, check_keys, decode_enum, decode_id, decode_int, parse_line
from metrics import inspect_line, racer_line, render_filter, render_leaderboard, render_report
from ops import OperationEngine, OperationError
from registry import Repository
from search import filter_racers, leader_rows


def dispatch(cmd, pairs, engine):
    """Route one parsed command and return output lines plus stop flag."""
    repository = engine.repository
    if cmd == "REGISTER":
        check_keys(pairs, {"id", "car", "pace", "grip"})
        racer_id = decode_id(pairs)
        car = decode_enum(pairs, "car", CARS, "BAD_CAR")
        pace = decode_int(pairs, "pace", 0, 100)
        grip = decode_int(pairs, "grip", 0, 100)
        racer = engine.register(racer_id, car, pace, grip)
        return [f"OK REGISTER id={racer.racer_id} status={racer.status} "
                f"score=0 best=-1 penalty=0"], False
    if cmd == "SPRINT":
        check_keys(pairs, {"id", "laps", "traffic", "weather"})
        racer_id = decode_id(pairs)
        laps = decode_int(pairs, "laps", 1, 8)
        traffic = decode_int(pairs, "traffic", 0, 100)
        weather = decode_enum(pairs, "weather", WEATHERS, "BAD_WEATHER", False) or "DRY"
        result = engine.sprint(racer_id, laps, traffic, weather)
        racer = result["racer"]
        return [f"OK SPRINT id={racer.racer_id} time={result['time']} "
                f"points={result['points']} best={racer.best_ms} runs={racer.runs} "
                f"score={racer.score} status={racer.status}"], False
    if cmd == "PENALTY":
        check_keys(pairs, {"id", "points"})
        racer_id = decode_id(pairs)
        points = decode_int(pairs, "points", 1, 50)
        racer = engine.penalty(racer_id, points)
        return [f"OK PENALTY id={racer.racer_id} penalty={racer.penalty} "
                f"status={racer.status}"], False
    if cmd == "UNDO":
        check_keys(pairs, set())
        if engine.journal.undo(repository) is None:
            raise OperationError("EMPTY_JOURNAL")
        return [f"OK UNDO remaining={engine.journal.depth()}"], False
    if cmd == "FILTER":
        check_keys(pairs, {"status", "car", "min_net"})
        status = decode_enum(pairs, "status", STATUSES, "BAD_STATUS", False)
        car = decode_enum(pairs, "car", CARS, "BAD_CAR", False)
        min_net = decode_int(pairs, "min_net", -1000000000, 1000000000, False)
        return render_filter(repository, filter_racers(repository, status, car, min_net)), False
    if cmd == "LEADERBOARD":
        check_keys(pairs, {"metric", "k"})
        metric = decode_enum(pairs, "metric", ("NET", "BEST", "RUNS"), "BAD_METRIC", False)
        metric = "net" if metric is None else metric.lower()
        limit = decode_int(pairs, "k", 1, 20, False)
        limit = 5 if limit is None else limit
        return render_leaderboard(metric, leader_rows(repository, metric, limit)), False
    if cmd == "INSPECT":
        check_keys(pairs, {"id"})
        racer_id = decode_id(pairs)
        racer = repository.get(racer_id)
        if racer is None:
            raise OperationError("NOT_FOUND")
        return [inspect_line(racer)], False
    if cmd == "REPORT":
        check_keys(pairs, set())
        return [render_report(repository)], False
    if cmd in ("EXIT", "QUIT"):
        if pairs:
            raise ParseError("BAD_ARG")
        return [], True
    raise ParseError("UNKNOWN_COMMAND")


def handle_line(line, engine):
    """Convert a raw line into a stable response and continuation flag."""
    if not line.strip():
        return [], False
    cmd, pairs, parse_error = parse_line(line)
    if parse_error is not None:
        return [f"ERR {parse_error.code}"], False
    try:
        return dispatch(cmd, pairs, engine)
    except (ParseError, OperationError) as error:
        return [f"ERR {error.code}"], False


def main():
    """Run the table router until EXIT, QUIT or end of input."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    for line in sys.stdin:
        lines, stop = handle_line(line, engine)
        for text in lines:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
