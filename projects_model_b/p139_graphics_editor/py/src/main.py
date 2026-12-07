"""Protocol router and stdin-to-stdout CLI loop."""
import sys

from journal import JournalLog
from lexer import parse_int, tokenize, valid_id
from metrics import MetricsCalculator
from ops import OperationEngine
from registry import Registry
from search import find, rank


def dispatch(registry, engine, journal, metrics, line):
    """Handle one non-blank input line; return (text, should_stop)."""
    tokens = tokenize(line)
    if not tokens:
        return "", False
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        if len(tokens) != 1:
            return "ERR SYNTAX", False
        return "", True
    if command == "NEW":
        return engine.create(tokens), False
    if command == "EDIT":
        return engine.edit(tokens), False
    if command == "REMOVE":
        return engine.remove(tokens), False
    if command == "UNDO":
        return engine.undo(tokens), False
    if command == "INSPECT":
        if len(tokens) != 2:
            return "ERR SYNTAX", False
        if tokens[1].upper() == "STATS":
            return metrics.stats(), False
        if not valid_id(tokens[1]):
            return "ERR ID", False
        image = registry.get(tokens[1])
        if image is None:
            return "ERR NOT_FOUND", False
        return metrics.inspect(image), False
    if command == "FIND":
        return find(registry, tokens[1:]), False
    if command == "RANK":
        return rank(registry, tokens[1:]), False
    return "ERR SYNTAX", False


def run(stream):
    """Consume the line protocol until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    metrics = MetricsCalculator(registry)
    for raw in stream:
        text, stop = dispatch(registry, engine, journal, metrics, raw.rstrip("\n"))
        if text:
            print(text)
        if stop:
            break
    return 0


def main():
    """Entry point for the Python oracle."""
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
