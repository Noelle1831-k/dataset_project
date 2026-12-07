"""Battle Kingdoms command router and stdin -> stdout protocol loop."""
import sys

import metrics
import ops
import search
from journal import JournalLog
from lexer import ArgError, parse_int, parse_name, require_args, tokenize
from registry import Registry


def inspect(registry, args):
    """Render one STATE record, or every record for INSPECT ALL."""
    require_args(args, 1)
    if args[0].upper() == "ALL":
        lines = [metrics.format_state(kingdom) for kingdom in registry.all()]
        lines.append("END INSPECT count={0}".format(registry.size()))
        return lines
    kingdom = registry.lookup(parse_name(args[0]))
    if kingdom is None:
        raise ArgError("NOT_FOUND")
    return [metrics.format_state(kingdom)]


def report(registry, journal, args):
    """Render one of the three supported REPORT projections."""
    if len(args) < 1:
        raise ArgError("ARG_COUNT")
    mode = args[0].upper()
    if mode == "SUMMARY":
        require_args(args, 1)
        return [metrics.format_summary(registry, journal)]
    if mode == "LEADERBOARD":
        require_args(args, 2)
        limit = parse_int(args[1], 1, search.MAX_RANK)
        return search.leaderboard_lines(registry.all(), limit)
    if mode == "FILTER":
        require_args(args, 4)
        return search.filter_lines(registry.all(), args[1:])
    raise ArgError("SYNTAX")


def route(tokens, registry, journal):
    """Dispatch a tokenised command; return its output lines and stop flag."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command in ("EXIT", "QUIT"):
        require_args(args, 0)
        return [], True
    if command == "INIT":
        return ops.init_kingdom(registry, journal, args), False
    if command == "BUILD":
        return ops.build(registry, journal, args), False
    if command == "RECRUIT":
        return ops.recruit(registry, journal, args), False
    if command == "RAID":
        return ops.raid(registry, journal, args), False
    if command == "ROLLBACK":
        return ops.rollback(registry, journal, args), False
    if command == "INSPECT":
        return inspect(registry, args), False
    if command == "REPORT":
        return report(registry, journal, args), False
    raise ArgError("CMD")


def run(stream, sink):
    """Consume the line protocol until EOF or an explicit EXIT/QUIT."""
    registry = Registry()
    journal = JournalLog()
    for raw in stream:
        tokens = tokenize(raw)
        if not tokens:
            continue
        try:
            lines, stop = route(tokens, registry, journal)
        except ArgError as err:
            sink.write("ERR {0}\n".format(err.code))
            continue
        except Exception:
            sink.write("ERR INTERNAL\n")
            continue
        for line in lines:
            sink.write(line + "\n")
        if stop:
            break
    return 0


def main():
    """Entry point mirroring the compiled ports."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
