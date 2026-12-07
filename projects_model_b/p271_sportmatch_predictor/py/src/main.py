"""Command router and the stdin -> stdout loop for the SportMatch Predictor."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

from domain import BASIS
from journal import Journal
from lexer import bounded_int, decode_sport, tokenize
from registry import Registry
import metrics
import ops
import search


def filter_command(registry, args):
    """FILTER <sport> <min_home_bp>: predicate scan with a probability floor."""
    if len(args) != 2:
        return ["ERR SYNTAX"]
    sport, error = decode_sport(args[0])
    if error is not None:
        return ["ERR " + error]
    minimum, error = bounded_int(args[1], 0, BASIS)
    if error is not None:
        return ["ERR " + error]
    rows = search.filter_matches(registry, sport, minimum)
    lines = ["FILTER %s %d COUNT=%d" % (sport, minimum, len(rows))]
    for match in rows:
        lines.append("%s %d" % (match.mid, match.p_home))
    return lines


def leaderboard_command(registry, args):
    """LEADERBOARD <k>: top resolved fixtures by accuracy score."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    limit, error = bounded_int(args[0], 1, 1000)
    if error is not None:
        return ["ERR " + error]
    rows = search.leaderboard(registry, limit)
    lines = ["LEADERBOARD %d" % limit]
    for rank, match in enumerate(rows, start=1):
        lines.append("%d %s %d %d" % (rank, match.mid, match.score, match.hit))
    return lines


def report_command(registry, args):
    """REPORT <id>: reasoning breakdown for a single fixture."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    match = registry.get(args[0])
    if match is None:
        return ["ERR NOT_FOUND"]
    return metrics.format_report(match)


def rollback_command(registry, journal, args):
    """ROLLBACK <n>: replay the snapshot recorded n mutations ago."""
    if len(args) != 1:
        return ["ERR SYNTAX"]
    steps, error = bounded_int(args[0], 1, 1000)
    if error is not None:
        return ["ERR " + error]
    restored = journal.rollback(registry, steps)
    if restored is None:
        return ["ERR NO_HISTORY"]
    return ["OK ROLLBACK %d RESTORED=%d" % (steps, restored)]


def route(registry, journal, command):
    """Dispatch one CommandLine, returning (output_lines, should_stop)."""
    verb, args = command.verb, list(command.args)
    if verb in ("EXIT", "QUIT"):
        if args:
            return ["ERR SYNTAX"], True
        return [], True
    if verb == "STATS":
        if args:
            return ["ERR SYNTAX"], False
        return metrics.format_stats(registry), False
    if verb == "FILTER":
        return filter_command(registry, args), False
    if verb == "LEADERBOARD":
        return leaderboard_command(registry, args), False
    if verb == "REPORT":
        return report_command(registry, args), False
    if verb == "ROLLBACK":
        return rollback_command(registry, journal, args), False
    if verb == "REGISTER":
        lines = ops.register(registry, args)
    elif verb == "FEATURE":
        lines = ops.feature(registry, args)
    elif verb == "PREDICT":
        lines = ops.predict(registry, args)
    elif verb == "RESULT":
        lines = ops.result(registry, args)
    else:
        return ["ERR UNKNOWN_COMMAND"], False
    if lines[0].startswith("ERR "):
        return lines, False
    journal.record(registry)
    return lines, False


def main():
    """Read lines until EXIT, QUIT or EOF; always terminate with status 0."""
    registry = Registry()
    journal = Journal(registry)
    for raw in sys.stdin:
        command = tokenize(raw)
        if command is None:
            continue
        lines, stop = route(registry, journal, command)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
