"""Table-driven command router and stdin-to-stdout protocol loop."""

import sys

import lexer
import metrics
import search
from journal import JournalLog
from ops import OperationEngine
from registry import Registry

STOP_COMMANDS = ("EXIT", "QUIT")


def handle(engine, line):
    """Route one raw line; return (output lines, stop flag)."""
    if lexer.is_comment(line):
        return [], False
    code, tokens = lexer.tokenize(line)
    if code != "OK":
        return ["ERR " + code], False
    command = tokens[0]
    if command in STOP_COMMANDS:
        return [], True
    code, pairs = lexer.collect_pairs(tokens[1:])
    if code != "OK":
        return ["ERR " + code], False
    if command == "REGISTER":
        code, lines = engine.register(pairs)
    elif command == "UPDATE":
        code, lines = engine.update(pairs)
    elif command == "REMOVE":
        code, lines = engine.remove(pairs)
    elif command == "ROLLBACK":
        code, lines = engine.rollback(pairs)
    elif command == "FILTER":
        code, lines = search.apply_filter(engine.registry, pairs)
    elif command == "LEADERBOARD":
        code, lines = search.leaderboard(engine.registry, pairs)
    elif command == "REPORT":
        code, args = metrics.parse_report(pairs)
        lines = []
        if code == "OK":
            lines = metrics.render_report(metrics.project(engine.registry, *args))
    else:
        code, lines = "E_CMD", []
    if code != "OK":
        return ["ERR " + code], False
    return lines, False


def run(stream):
    """Consume the line protocol until EOF or an explicit stop command."""
    engine = OperationEngine(Registry(), JournalLog())
    output = []
    for raw in stream:
        lines, stop = handle(engine, raw.rstrip("\r\n"))
        output.extend(lines)
        if stop:
            break
    if output:
        sys.stdout.write("\n".join(output) + "\n")
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin))
