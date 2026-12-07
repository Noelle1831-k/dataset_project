"""ShopSearch stdin/stdout router and deterministic event loop."""
import sys
from lexer import LexError, tokenize
from ops import OperationEngine
from metrics import render_report
from search import run_leaderboard, run_search


def dispatch(engine, command, args):
    """Route one parsed command to its domain service."""
    if command == "REGISTER":
        pid = engine.register(args)
        return ["OK REGISTER id=%s" % pid]
    if command == "UPDATE":
        pid = engine.update(args)
        return ["OK UPDATE id=%s" % pid]
    if command == "REMOVE":
        pid = engine.remove(args)
        return ["OK REMOVE id=%s" % pid]
    if command == "SEARCH":
        return run_search(engine.registry, args)
    if command == "LEADERBOARD":
        return run_leaderboard(engine.registry, args)
    if command == "REPORT":
        if args:
            raise LexError("SYNTAX", "REPORT takes no arguments")
        return render_report(engine.registry.all())
    if command == "ROLLBACK":
        undone, remaining = engine.rollback(args)
        return ["OK ROLLBACK undone=%d remaining=%d" % (undone, remaining)]
    raise LexError("SYNTAX", "unknown command")


def run_lines(lines, engine=None):
    """Consume an iterable of input lines and yield protocol output lines."""
    engine = engine or OperationEngine()
    for line in lines:
        tokens = tokenize(line)
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) != 1:
                yield "ERR SYNTAX"
                continue
            break
        try:
            for output in dispatch(engine, command, tokens[1:]):
                yield output
        except LexError as exc:
            yield "ERR %s" % exc.code
        except Exception:
            yield "ERR SYNTAX"


def main():
    """CLI entry point: all protocol errors still terminate with status zero."""
    for output in run_lines(sys.stdin):
        print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
