"""Command router and stdin-to-stdout loop for the style audit engine."""

import sys

import journal
import lexer
import metrics
import ops
import registry
import search


def dispatch(tokens, engine, calculator):
    """Handle one tokenized command and return (lines, should_stop)."""
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return engine.register(tokens), False
    if command == "AUDIT":
        return engine.audit(tokens), False
    if command == "REMOVE":
        return engine.remove(tokens), False
    if command == "ROLLBACK":
        return engine.rollback(tokens), False
    if command == "FILTER":
        return search.handle_filter(engine.registry, tokens), False
    if command == "LEADERBOARD":
        return search.handle_leaderboard(engine.registry, tokens), False
    if command == "REPORT":
        return metrics.handle_report(engine.registry, tokens, calculator), False
    return ["ERR UNKNOWN_COMMAND"], False


def main():
    """Wire the modules, consume protocol lines, and preserve exit status zero."""
    repo = registry.Registry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(repo, log)
    calculator = metrics.MetricsCalculator()
    for raw in sys.stdin:
        tokens = lexer.tokenize(raw)
        if not tokens:
            continue
        lines, stop = dispatch(tokens, engine, calculator)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
