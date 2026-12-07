"""stdin/stdout command loop for the collage frame engine."""
import sys
from journal import JournalLog
from lexer import decode_int, tokenize
from metrics import build_report
from ops import OperationEngine
from registry import Registry
from search import run_filter


def main():
    registry = Registry()
    journal = JournalLog()
    journal.commit(registry)
    engine = OperationEngine(registry)
    for line in sys.stdin:
        tokens = tokenize(line)
        if not tokens:
            continue
        command, args = tokens[0].upper(), tokens[1:]
        if command in ("EXIT", "QUIT"):
            break
        if command == "REGISTER":
            ok, lines = engine.register(args)
        elif command == "PLACE":
            ok, lines = engine.place(args)
        elif command == "UPDATE":
            ok, lines = engine.update(args)
        elif command == "REMOVE":
            ok, lines = engine.remove(args)
        elif command == "FILTER":
            ok, lines = run_filter(registry, args)
        elif command == "REPORT" and not args:
            ok, lines = True, build_report(registry)
        elif command == "ROLLBACK":
            steps = decode_int(args[0], 1, 100000) if len(args) == 1 else None
            remaining = journal.rollback(registry, steps) if steps is not None else None
            if remaining is None:
                ok, lines = False, ["ERR ROLLBACK_RANGE"]
            else:
                ok, lines = True, [f"OK ROLLBACK steps={steps} remaining={remaining}"]
        else:
            ok, lines = False, ["ERR UNKNOWN_COMMAND"]
        for output_line in lines:
            print(output_line)
        if ok and engine.mutated:
            journal.commit(registry)
            engine.mutated = False


if __name__ == "__main__":
    main()
