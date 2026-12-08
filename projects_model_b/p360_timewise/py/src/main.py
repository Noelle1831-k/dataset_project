"""Command table and stdin-to-stdout protocol loop."""
import sys
from lexer import (CommandError, lex_line, parse_int, parse_name, parse_status,
                   require_arity)
from registry import TaskRegistry
from journal import JournalLog
from ops import OperationEngine
from search import filter_tasks
from metrics import render_report, render_task


def dispatch(verb, args, engine, registry):
    """Route one parsed command to a validated domain action."""
    if verb == "REGISTER":
        require_arity(args, 4)
        task_id = parse_name(args[0], 16)
        title = parse_name(args[1], 24)
        priority = parse_int(args[2], 1, 5)
        estimate = parse_int(args[3], 1, 600)
        return engine.register(task_id, title, priority, estimate)
    if verb == "UPDATE":
        require_arity(args, 3)
        task_id = parse_name(args[0], 16)
        return engine.update(task_id, parse_int(args[1], 1, 5),
                             parse_int(args[2], 1, 600))
    if verb == "PROGRESS":
        require_arity(args, 2)
        task_id = parse_name(args[0], 16)
        return engine.progress(task_id, parse_int(args[1], 1, 1440))
    if verb == "REMOVE":
        require_arity(args, 1)
        return engine.remove(parse_name(args[0], 16))
    if verb == "FILTER":
        require_arity(args, 4)
        status = parse_status(args[0], True)
        low = parse_int(args[1], 1, 5)
        high = parse_int(args[2], 1, 5)
        if low > high:
            raise CommandError("BAD_ARG")
        limit = parse_int(args[3], 1, 100)
        chosen = filter_tasks(registry.all_tasks(), status, low, high, limit)
        return [f"OK FILTER count={len(chosen)}"] + [render_task(task) for task in chosen]
    if verb == "REPORT":
        require_arity(args, 0)
        return [render_report(registry)]
    if verb == "ROLLBACK":
        require_arity(args, 1)
        return engine.rollback(parse_int(args[0], 1, 10000))
    raise CommandError("UNKNOWN")


def run(lines):
    """Execute protocol lines until EOF or an exit verb."""
    registry = TaskRegistry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    output = []
    for raw in lines.splitlines():
        parsed = lex_line(raw)
        if parsed is None:
            continue
        verb, args = parsed
        if verb in ("EXIT", "QUIT"):
            break
        try:
            output.extend(dispatch(verb, args, engine, registry))
        except CommandError as error:
            output.append(f"ERR {error.code}")
        except Exception:
            output.append("ERR SYNTAX")
    return "\n".join(output)


def main() -> int:
    """Read all stdin and emit the deterministic transcript."""
    transcript = run(sys.stdin.read())
    if transcript:
        print(transcript)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
