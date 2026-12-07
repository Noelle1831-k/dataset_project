"""Command table router and stdin -> stdout engine loop."""
import sys
from journal import JournalLog
from lexer import command_of, decode_int, decode_id, parse_kv, tokens
from metrics import build_report
from ops import register, remove, route, update
from registry import Registry
from search import filter_roads


def mutate(engine, journal, registry, operation, args):
    """Run one snapshot-protected mutation."""
    journal.remember(registry)
    try:
        return operation(registry, args)
    except Exception:
        journal.stack.pop()
        raise


def handle(engine, journal, verb, args):
    """Dispatch one command and return output lines, or None to stop."""
    if verb in ("EXIT", "QUIT"):
        return None
    if verb == "ROLLBACK":
        kv = parse_kv(args, {"steps"})
        return journal.rollback(engine, decode_int(kv.get("steps"), 1, 10**6))
    if verb == "FILTER":
        return filter_roads(engine, args)
    if verb == "REPORT":
        if args:
            raise ValueError("SYNTAX")
        return build_report(engine)
    operations = {"REGISTER": register, "UPDATE": update, "REMOVE": remove, "ROUTE": route}
    operation = operations.get(verb)
    if operation is None:
        raise ValueError("SYNTAX")
    if verb == "ROUTE":
        return operation(engine, args)
    return mutate(engine, journal, engine, operation, args)


def main():
    """Read lines until EOF or an explicit exit verb."""
    engine = Registry()
    journal = JournalLog()
    for raw in sys.stdin:
        parts = tokens(raw)
        if not parts:
            continue
        verb, args = command_of(parts)
        try:
            result = handle(engine, journal, verb, args)
            if result is None:
                return 0
            for line in result:
                print(line)
        except ValueError as error:
            print(f"ERR {error.args[0] if error.args else 'ARG'}")
        except Exception:
            print("ERR ARG")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
