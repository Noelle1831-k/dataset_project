"""Command router and stdin -> stdout protocol loop."""
import sys
from typing import List

from domain import parse_color
from journal import Journal
from lexer import MAX_TOP, command_of, lex_int, tokenize
from metrics import evaluate, render_eval, render_stats, rollup
from ops import OperationEngine
from registry import Registry
from search import filter_blocks, leaderboard, scan_links


def handle_query(tokens: List[str], registry: Registry, journal: Journal) -> List[str]:
    """Dispatch QUERY subcommands and render bounded scan results."""
    if len(tokens) < 2:
        return ["ERR ARG_COUNT"]
    kind = tokens[1].upper()
    if kind == "BLOCKS":
        color = None
        if len(tokens) == 3 and tokens[2].lower().startswith("color="):
            color = parse_color(tokens[2].split("=", 1)[1])
            if color is None:
                return ["ERR COLOR"]
        elif len(tokens) != 2:
            return ["ERR ARG_COUNT"]
        rows = filter_blocks(registry, color)
        lines = ["OK QUERY BLOCKS n=%d" % len(rows)]
        for row in rows:
            lines.append("BLOCK id=%d color=%s cell=%d,%d" % (
                row["id"], row["color"], row["row"], row["col"]))
        return lines
    if kind == "LINKS":
        if len(tokens) != 2:
            return ["ERR ARG_COUNT"]
        rows = scan_links(registry)
        lines = ["OK QUERY LINKS n=%d" % len(rows)]
        for row in rows:
            lines.append("LINK a=%d b=%d color=%s" % (row["a"], row["b"], row["color"]))
        return lines
    if kind == "TOP":
        if len(tokens) != 3:
            return ["ERR ARG_COUNT"]
        limit = lex_int(tokens[2], 1, MAX_TOP)
        if limit is None:
            return ["ERR RANGE"]
        rows = leaderboard(registry, limit)
        lines = ["OK QUERY TOP n=%d" % len(rows)]
        for index, row in enumerate(rows, 1):
            lines.append("RANK rank=%d color=%s links=%d score=%d" % (
                index, row["color"], row["links"], row["score"]))
        return lines
    if kind == "STATS":
        if len(tokens) != 2:
            return ["ERR ARG_COUNT"]
        return render_stats(rollup(registry))
    if kind == "HISTORY":
        if len(tokens) != 2:
            return ["ERR ARG_COUNT"]
        actions = journal.history()
        lines = ["OK QUERY HISTORY n=%d" % len(actions)]
        for index, action in enumerate(actions, 1):
            lines.append("HIST seq=%d action=%s" % (index, action))
        return lines
    return ["ERR QUERY"]


def run(text: str) -> List[str]:
    """Execute a complete protocol session and return output lines."""
    registry, journal = Registry(), Journal()
    operations = OperationEngine(registry, journal)
    output: List[str] = []
    for raw in text.splitlines():
        tokens = tokenize(raw)
        if not tokens:
            continue
        command = command_of(tokens)
        if command in ("EXIT", "QUIT"):
            break
        if command == "INIT":
            output.extend(operations.init(tokens))
            continue
        if registry.width <= 0:
            output.append("ERR STATE")
            continue
        if command == "PLACE":
            output.extend(operations.place(tokens))
        elif command == "LINK":
            output.extend(operations.link(tokens))
        elif command == "UNDO":
            output.extend(operations.undo() if len(tokens) == 1 else ["ERR ARG_COUNT"])
        elif command == "EVAL":
            output.extend(render_eval(evaluate(registry)) if len(tokens) == 1 else ["ERR ARG_COUNT"])
        elif command == "QUERY":
            output.extend(handle_query(tokens, registry, journal))
        else:
            output.append("ERR UNKNOWN_CMD")
    return output


def main() -> None:
    """Read all stdin, emit output and terminate successfully."""
    lines = run(sys.stdin.read())
    if lines:
        sys.stdout.write("\n".join(lines) + "\n")
    sys.exit(0)


if __name__ == "__main__":
    main()
