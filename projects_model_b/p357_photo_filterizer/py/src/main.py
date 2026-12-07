"""Command router and stdin-to-stdout loop for Photo Filterizer."""

import sys

from domain import DomainError, decode_filter
from journal import JournalLog
from lexer import ParseError, decode_id, decode_int, decode_word, is_blank, parse_line
from metrics import format_ranking, format_results, render_report
from ops import OperationEngine, require_keys
from registry import PhotoRegistry
from search import leaderboard, order_photos, select_photos, truncate


def handle_filter(fields, registry):
    """Route regular filtering and the leaderboard query variant."""
    if "mode" in fields:
        require_keys(fields, ("mode", "top"))
        mode = decode_word(fields["mode"])
        if mode != "leaderboard":
            raise ParseError("ARG", "unsupported mode")
        top = decode_int(fields["top"], 0, 1000000)
        ranked = leaderboard(registry.all(), top)
        return format_ranking(ranked)
    require_keys(fields, ("filter",), ("min", "max", "order", "top"))
    filter_name = decode_filter(fields["filter"])
    if filter_name == "none":
        raise ParseError("ARG", "filter=none is not a query filter")
    minimum = decode_int(fields["min"], 0, 100) if "min" in fields else None
    maximum = decode_int(fields["max"], 0, 100) if "max" in fields else None
    if minimum is not None and maximum is not None and minimum > maximum:
        raise ParseError("RANGE", "min exceeds max")
    order = decode_word(fields["order"]) if "order" in fields else "id"
    if order not in ("id", "score", "intensity"):
        raise ParseError("ARG", "unsupported order")
    chosen = select_photos(registry.all(), filter_name, minimum, maximum)
    chosen = order_photos(chosen, order)
    if "top" in fields:
        chosen = truncate(chosen, decode_int(fields["top"], 0, 1000000))
    return format_results(chosen)


def dispatch(command, fields, registry, engine, journal):
    """Execute one parsed command and return output lines."""
    if command == "LOAD":
        return [engine.load(fields)]
    if command == "APPLY":
        return [engine.apply(fields)]
    if command == "UPDATE":
        return [engine.update(fields)]
    if command == "ROLLBACK":
        return [engine.rollback(fields)]
    if command == "INSPECT":
        return [engine.inspect(fields)]
    if command == "FILTER":
        return handle_filter(fields, registry)
    if command == "REPORT":
        require_keys(fields, ())
        return [render_report(registry, journal)]
    if command in ("EXIT", "QUIT"):
        require_keys(fields, ())
        return ["OK BYE"]
    raise ParseError("UNKNOWN_CMD", "unknown command")


def run_stream(lines):
    """Consume protocol lines until EXIT, QUIT or end of input."""
    registry = PhotoRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in lines:
        if is_blank(raw):
            continue
        try:
            command, fields = parse_line(raw)
            output = dispatch(command, fields, registry, engine, journal)
            for line in output:
                print(line)
            if command in ("EXIT", "QUIT"):
                return 0
        except (ParseError, DomainError) as error:
            print("ERR " + error.code)
        except (ValueError, TypeError, KeyError):
            print("ERR ARG")
    return 0


def main():
    """Entry point for the stdin/stdout CLI."""
    sys.exit(run_stream(sys.stdin))


if __name__ == "__main__":
    main()
