"""Line-protocol router and executable stdin/stdout loop."""

import sys

from lexer import parse_fields, parse_int, tokenize
from metrics import (
    compute_stats,
    render_elements,
    render_leaderboard,
    render_stats,
)
from ops import OperationEngine
from search import filter_elements, leaderboard, parse_filter


def handle_line(line, engine):
    """Route one non-empty command, returning output and stop flag."""
    tokens = tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    arguments = tokens[1:]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return engine.register(arguments), False
    if command == "UPDATE":
        return engine.update(arguments), False
    if command == "REMOVE":
        return engine.remove(arguments), False
    if command == "ROLLBACK":
        return engine.rollback(arguments), False
    if command == "FILTER":
        criteria, error = parse_filter(arguments)
        if error is not None:
            return [error], False
        selected = filter_elements(engine.repository.items(), criteria)
        return render_elements(selected), False
    if command == "LEADERBOARD":
        fields, error = parse_fields(arguments, {"k"})
        if error is not None or "k" not in fields:
            return ["ERR ARG"], False
        limit, error = parse_int(fields["k"], 1, 1000000)
        if error is not None:
            return [error], False
        ranked = leaderboard(engine.repository.items(), limit)
        return render_leaderboard(ranked), False
    if command == "STATS":
        if arguments:
            return ["ERR ARG"], False
        stats = compute_stats(engine.repository.items())
        return render_stats(stats), False
    return ["ERR ARG"], False


def run():
    """Read commands until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw_line in sys.stdin:
        line = raw_line.strip()
        if not line:
            continue
        lines, stop = handle_line(line, engine)
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
