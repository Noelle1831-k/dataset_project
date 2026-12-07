"""Command router and stdin-to-stdout loop for the price assistant."""
from __future__ import annotations

import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


def dispatch(command: str, args: list[str], engine: ops.OperationEngine,
             repo: registry.Repository) -> list[str] | None:
    """Route one parsed command, returning lines or None for process exit."""
    if command in ("EXIT", "QUIT"):
        if args:
            raise domain.DomainError(domain.BAD_SYNTAX)
        return None
    if command == "REGISTER":
        return [engine.register(args)]
    if command == "UPDATE":
        return [engine.update(args)]
    if command == "REMOVE":
        return [engine.remove(args)]
    if command == "ROLLBACK":
        return [engine.rollback(args)]
    if command == "FILTER":
        return search.filter_offers(repo, args)
    if command == "COMPARE":
        return search.compare_product(repo, args)
    if command == "REPORT":
        return metrics.render_report(repo, args)
    raise domain.DomainError(domain.UNKNOWN)


def run(lines: list[str]) -> int:
    """Execute a batch of protocol lines and classify recoverable errors."""
    repo = registry.Repository()
    log = journal.JournalLog()
    engine = ops.OperationEngine(repo, log)
    for raw in lines:
        if not raw.strip():
            continue
        tokens = lexer.tokenize(raw)
        if not lexer.token_budget_ok(tokens):
            print(domain.BAD_SYNTAX)
            continue
        command = lexer.normalize_command(tokens[0])
        try:
            output = dispatch(command, tokens[1:], engine, repo)
        except domain.DomainError as exc:
            print(exc.code)
            continue
        except Exception:
            print(domain.BAD_ARG)
            continue
        if output is None:
            break
        for line in output:
            print(line)
    return 0


def main() -> int:
    """Read the protocol from stdin, ignoring all external state."""
    return run(sys.stdin.read().splitlines())


if __name__ == "__main__":
    raise SystemExit(main())
