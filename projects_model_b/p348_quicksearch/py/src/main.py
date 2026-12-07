"""QuickSearch stdin-to-stdout command router."""

import sys

import lexer
import metrics
import registry
import search
from journal import JournalLog
from ops import OperationEngine


def dispatch(engine, command, arguments):
    """Handle one non-blank command and return output lines plus stop flag."""
    if command in ("EXIT", "QUIT"):
        if arguments:
            return ["ERR BAD_ARG"], False
        return ["BYE"], True
    if command not in ("REGISTER", "UPDATE", "REMOVE", "SEARCH",
                       "FILTER", "ROLLBACK"):
        return ["ERR UNKNOWN_CMD"], False
    pairs, error = lexer.decode_pairs(arguments)
    if error is not None:
        return ["ERR " + error], False
    if command == "REGISTER":
        lines, error = engine.register(pairs)
    elif command == "UPDATE":
        lines, error = engine.update(pairs)
    elif command == "REMOVE":
        lines, error = engine.remove(pairs)
    elif command == "ROLLBACK":
        lines, error = engine.rollback(pairs)
    elif command == "SEARCH":
        parsed, error = search.parse_search(pairs)
        if error is None:
            hits = search.search_books(engine.registry.all_books(),
                                       parsed["query"], parsed["limit"])
            report = metrics.evaluate_metrics([book for book, _ in hits])
            lines = [metrics.render_header("SEARCH", len(hits))]
            lines.extend(metrics.render_book(book, score) for book, score in hits)
            lines.append(metrics.render_stats(report))
    else:
        parsed, error = search.parse_filter(pairs)
        if error is None:
            selected = search.filter_books(engine.registry.all_books(), parsed)
            report = metrics.evaluate_metrics(selected)
            lines = [metrics.render_header("FILTER", len(selected))]
            lines.extend(metrics.render_book(book, 0) for book in selected)
            lines.append(metrics.render_stats(report))
    if error is not None:
        return ["ERR " + error], False
    return lines, False


def main():
    """Consume commands until EOF or an explicit exit."""
    store = registry.Registry()
    journal = JournalLog()
    engine = OperationEngine(store, journal)
    lines = sys.stdin.read().splitlines()
    index = 0
    while index < len(lines):
        command, arguments = lexer.parse_line(lines[index])
        index += 1
        if command is None:
            continue
        output, stop = dispatch(engine, command, arguments)
        if output:
            sys.stdout.write("\n".join(output) + "\n")
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
