"""CLI table router and stdin-to-stdout execution loop."""
import sys
from lexer import LexError, decode_int, key_values, tokenize
from registry import Registry
from journal import Journal
from ops import register, update, defeat
from search import filter_records
from metrics import report

reg = Registry()
journal = Journal()


def mutate(handler, pairs):
    """Run a mutation and only retain its undo point when it succeeds."""
    journal.record(reg)
    try:
        lines = handler(reg, pairs)
    except Exception:
        journal.snapshots.pop()
        raise
    if lines and not lines[0].startswith("OK"):
        journal.snapshots.pop()
    return lines


def route(verb, pairs):
    """Dispatch one parsed command and return zero or more output lines."""
    if verb == "REGISTER":
        return mutate(register, pairs)
    if verb == "UPDATE":
        return mutate(update, pairs)
    if verb == "DEFEAT":
        return mutate(defeat, pairs)
    if verb == "INSPECT":
        if set(pairs) != {"id"}:
            raise LexError("inspect shape")
        mid = decode_int(pairs["id"])
        monster = reg.get(mid)
        return [monster.line()] if monster else ["ERR NOT_FOUND id=%d" % mid]
    if verb == "FILTER":
        return filter_records(reg, pairs)
    if verb == "ROLLBACK":
        if set(pairs) != {"n"}:
            raise LexError("rollback shape")
        return [journal.rollback(reg, decode_int(pairs["n"]))]
    if verb == "REPORT":
        if pairs:
            raise LexError("report shape")
        return [report(reg)]
    return ["ERR UNKNOWN verb=%s" % verb]


def main():
    """Consume commands until EOF, EXIT, or QUIT without ever crashing."""
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if not tokens:
            continue
        verb = tokens[0].upper()
        if verb in ("EXIT", "QUIT"):
            return 0
        try:
            lines = route(verb, key_values(tokens))
        except LexError:
            lines = ["ERR SYNTAX"]
        except (ValueError, TypeError, KeyError, AttributeError):
            lines = ["ERR ARG"]
        for line in lines:
            print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
