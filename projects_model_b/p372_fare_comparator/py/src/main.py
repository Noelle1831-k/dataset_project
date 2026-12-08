"""stdin-to-stdout command router for the fare comparator."""
import sys
from domain import filter_request, k_request
from journal import JournalLog
from lexer import InputError, parse_line
from metrics import render_filter, render_leaderboard, render_report
from ops import OperationEngine
from registry import Registry
from search import filter_quotes, leaderboard, statistics


def dispatch(engine, command, pairs):
    """Route one decoded command to its operation."""
    if command == "REGISTER":
        return engine.register(pairs)
    if command == "UPDATE":
        return engine.update(pairs)
    if command == "QUOTE":
        return engine.quote(pairs)
    if command == "FILTER":
        mode, maximum = filter_request(pairs)
        return render_filter(filter_quotes(engine.registry.quotes, mode, maximum))
    if command == "LEADERBOARD":
        limit = k_request(pairs)
        return render_leaderboard(leaderboard(engine.registry.quotes, limit))
    if command == "ROLLBACK":
        return engine.rollback(pairs)
    if command == "REPORT":
        if pairs:
            raise InputError("BAD_SYNTAX")
        stats = statistics(engine.registry.quotes)
        return render_report(stats, engine.registry.provider_count())
    raise InputError("UNKNOWN_COMMAND")


def run(stream, out):
    """Consume protocol lines until EOF or an exit token."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        if line.upper() in ("EXIT", "QUIT"):
            break
        try:
            command, pairs = parse_line(line)
            lines = dispatch(engine, command, pairs)
            for reply in lines:
                out.write(reply + "\n")
        except InputError as error:
            out.write("ERR " + error.code + "\n")
    out.flush()


def main():
    """CLI entry point."""
    run(sys.stdin, sys.stdout)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
