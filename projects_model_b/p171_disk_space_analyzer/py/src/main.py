"""Disk Analyzer CLI router and stdin loop."""
import sys

from journal import JournalLog
from lexer import parse_kind, parse_size, tokenize, valid_path
from metrics import render_items, render_report, summarize
from ops import OperationEngine
from registry import Registry
from search import filter_entries, top_entries


def handle(tokens, engine, registry):
    """Route one tokenized command; return (text, should_stop)."""
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return None, True
    if command == "ADD" and len(tokens) == 4:
        kind = parse_kind(tokens[3])
        size = parse_size(tokens[2])
        if not valid_path(tokens[1]) or kind is None or size is None:
            return "ERR ARG", False
        message, alert = engine.add(tokens[1], size, kind)
        return message + ("\n" + alert if alert else ""), False
    if command == "UPDATE" and len(tokens) == 3:
        size = parse_size(tokens[2])
        if not valid_path(tokens[1]) or size is None:
            return "ERR ARG", False
        message, alert = engine.update(tokens[1], size)
        return message + ("\n" + alert if alert else ""), False
    if command == "REMOVE" and len(tokens) == 2:
        if not valid_path(tokens[1]):
            return "ERR ARG", False
        return engine.remove(tokens[1])[0], False
    if command == "ROLLBACK" and len(tokens) == 2:
        steps = parse_size(tokens[1])
        if steps is None:
            return "ERR ARG", False
        return engine.rollback(steps)[0], False
    if command == "FILTER" and len(tokens) == 3:
        kind, minimum = parse_kind(tokens[1]), parse_size(tokens[2])
        if kind is None or minimum is None:
            return "ERR ARG", False
        return render_items("FILTER", filter_entries(registry.entries(), kind, minimum)), False
    if command == "TOP" and len(tokens) == 2:
        limit = parse_size(tokens[1])
        if limit is None:
            return "ERR ARG", False
        return render_items("TOP", top_entries(registry.entries(), limit)), False
    if command == "REPORT" and len(tokens) == 1:
        return render_report(summarize(registry.entries())), False
    return "ERR SYNTAX", False


def run():
    """Consume lines until EOF or an explicit exit command."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        text, stop = handle(tokens, engine, registry)
        if text is not None:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
