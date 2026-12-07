"""Daily Routine Tracker stdin/stdout command router."""
import sys

from domain import METRIC_NAMES
from journal import JournalLog
from lexer import (LexError, decode_args, parse_days, parse_id, parse_int,
                   parse_name, reject_unknown, require, tokenize)
from metrics import format_board_header, format_rank, format_report
import ops as operations
from registry import Registry
from search import leaderboard


def emit_error(code):
    """Print a recoverable protocol error."""
    print("ERR " + code)


def emit_result(result):
    """Print a successful operation or its stable error code."""
    if not result["ok"]:
        emit_error(result["code"])
        return
    if "id" in result:
        print("OK {} id={} version={}".format(result["command"],
              result["id"], result["version"]))
    else:
        print("OK ROLLBACK version={}".format(result["version"]))


def handle_register(args, engine):
    """Validate and apply a REGISTER command."""
    reject_unknown(args, ("id", "name", "target", "priority", "days"))
    require(args, "id", "name", "target", "priority", "days")
    result = engine.register(parse_id(args["id"]), parse_name(args["name"]),
                             parse_int(args["target"], 1, 1440),
                             parse_int(args["priority"], 1, 5),
                             parse_days(args["days"]))
    result["command"] = "REGISTER"
    emit_result(result)


def handle_log(args, engine):
    """Validate and apply a LOG command."""
    reject_unknown(args, ("id", "slot", "minutes"))
    require(args, "id", "slot", "minutes")
    result = engine.log(parse_id(args["id"]), parse_int(args["slot"], 0, 27),
                        parse_int(args["minutes"], 0, 1440))
    result["command"] = "LOG"
    emit_result(result)


def handle_update(args, engine):
    """Validate optional update fields and mutate a routine."""
    reject_unknown(args, ("id", "target", "priority", "days"))
    require(args, "id")
    target = parse_int(args["target"], 1, 1440) if "target" in args else None
    priority = parse_int(args["priority"], 1, 5) if "priority" in args else None
    days_mask = parse_days(args["days"]) if "days" in args else None
    result = engine.update(parse_id(args["id"]), target, priority, days_mask)
    result["command"] = "UPDATE"
    emit_result(result)


def handle_remove(args, engine):
    """Validate and apply a REMOVE command."""
    reject_unknown(args, ("id",))
    require(args, "id")
    result = engine.remove(parse_id(args["id"]))
    result["command"] = "REMOVE"
    emit_result(result)


def handle_leaderboard(args, registry):
    """Filter, rank, and print a deterministic top-K leaderboard."""
    reject_unknown(args, ("metric", "limit", "priority", "min"))
    require(args, "metric", "limit")
    metric = args["metric"]
    if metric not in METRIC_NAMES:
        raise LexError("BAD_VALUE")
    limit = parse_int(args["limit"], 1, 10)
    priority = parse_int(args["priority"], 1, 5) if "priority" in args else None
    minimum = parse_int(args["min"], 0, 100000) if "min" in args else 0
    rows = leaderboard(registry.routines, metric, limit, priority, minimum)
    print(format_board_header(metric, len(rows)))
    for index, stats in enumerate(rows, 1):
        print(format_rank(index, stats, metric))


def handle_report(args, registry):
    """Print the full metric report for one live routine."""
    reject_unknown(args, ("id",))
    require(args, "id")
    routine = registry.find(parse_id(args["id"]))
    if routine is None:
        raise LexError("NOT_FOUND")
    from metrics import routine_stats
    print(format_report(routine_stats(routine)))


def handle_line(line, registry, engine):
    """Route one protocol line and return True when the loop should stop."""
    if len(line) > 512:
        emit_error("LINE_TOO_LONG")
        return False
    tokens = tokenize(line)
    if not tokens:
        return False
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        if len(tokens) > 1:
            emit_error("SYNTAX")
            return False
        return True
    if command == "REGISTER":
        handle_register(decode_args(tokens[1:]), engine)
    elif command == "LOG":
        handle_log(decode_args(tokens[1:]), engine)
    elif command == "UPDATE":
        handle_update(decode_args(tokens[1:]), engine)
    elif command == "REMOVE":
        handle_remove(decode_args(tokens[1:]), engine)
    elif command == "ROLLBACK":
        reject_unknown(decode_args(tokens[1:]), ())
        emit_result(engine.rollback())
    elif command == "LEADERBOARD":
        handle_leaderboard(decode_args(tokens[1:]), registry)
    elif command == "REPORT":
        handle_report(decode_args(tokens[1:]), registry)
    else:
        emit_error("UNKNOWN_COMMAND")
    return False


def main():
    """Create state and process lines until EOF or an exit command."""
    registry = Registry()
    engine = operations.OperationEngine(registry, JournalLog())
    for raw in sys.stdin:
        try:
            if handle_line(raw.rstrip("\n"), registry, engine):
                break
        except LexError as error:
            emit_error(error.code)
    return 0


if __name__ == "__main__":
    sys.exit(main())
