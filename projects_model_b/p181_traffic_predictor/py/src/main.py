"""Table-driven command router and stdin/stdout execution loop."""
import sys
from lexer import is_token, lex_line, parse_bounded, parse_int
from metrics import format_filter, format_leaderboard, format_report, report
from ops import OperationEngine
import search


def _error(code):
    return ["ERR " + code]


def handle(engine, command, args):
    if command == "REGISTER":
        result = engine.register(args)
        if not result["ok"]:
            return _error(result["code"])
        return ["OK REGISTER id=%s corridor=%s" % (result["id"], result["corridor"])]
    if command == "UPDATE":
        result = engine.update(args)
        if not result["ok"]:
            return _error(result["code"])
        return ["OK UPDATE id=%s field=%s value=%s" % (
            result["id"], result["field"], result["value"])]
    if command == "PREDICT":
        if len(args) != 2:
            return _error("BAD_ARITY")
        sid, raw_hour = args
        if not is_token(sid):
            return _error("BAD_ID")
        hour, err = parse_bounded(raw_hour, 0, 23)
        if err is not None:
            return _error(err)
        result = engine.forecast(sid, hour)
        if not result["ok"]:
            return _error(result["code"])
        segment, forecast = result["segment"], result["forecast"]
        return ["PREDICT id=%s hour=%d speed_kph=%d travel_sec=%d delay_sec=%d "
                "demand_vph=%d level=%s alert=%d" % (
                    segment.sid, hour, forecast["speed"], forecast["travel"],
                    forecast["delay"], forecast["demand"], forecast["level"],
                    forecast["alert"])]
    if command == "FILTER":
        if len(args) != 3:
            return _error("BAD_ARITY")
        corridor, raw_hour, raw_delay = args
        if not is_token(corridor):
            return _error("BAD_ID")
        hour, err = parse_bounded(raw_hour, 0, 23)
        if err is not None:
            return _error(err)
        max_delay, err = parse_bounded(raw_delay, 0, 100000)
        if err is not None:
            return _error(err)
        rows = search.filter_corridor(engine.registry, corridor, hour, max_delay)
        return [format_filter(corridor, hour, max_delay, rows)]
    if command == "LEADERBOARD":
        if len(args) != 2:
            return _error("BAD_ARITY")
        hour, err = parse_bounded(args[0], 0, 23)
        if err is not None:
            return _error(err)
        limit, err = parse_bounded(args[1], 1, 50)
        if err is not None:
            return _error(err)
        rows, total = search.leaderboard(engine.registry, hour, limit)
        return format_leaderboard(hour, limit, rows, total)
    if command == "REPORT":
        if len(args) != 1:
            return _error("BAD_ARITY")
        hour, err = parse_bounded(args[0], 0, 23)
        if err is not None:
            return _error(err)
        return [format_report(hour, report(engine.registry, hour, engine.alerts))]
    if command == "ROLLBACK":
        if len(args) != 1:
            return _error("BAD_ARITY")
        steps, err = parse_bounded(args[0], 0, 1000)
        if err is not None:
            return _error(err)
        result = engine.rollback(steps)
        if not result["ok"]:
            return _error(result["code"])
        return ["ROLLBACK requested=%d restored=%d" % (
            result["requested"], result["restored"])]
    return _error("UNKNOWN_COMMAND")


def main():
    engine = OperationEngine()
    for raw_line in sys.stdin:
        parsed = lex_line(raw_line)
        if parsed is None:
            continue
        command, args = parsed
        if command in ("EXIT", "QUIT"):
            break
        for line in handle(engine, command, args):
            print(line)


if __name__ == "__main__":
    main()
