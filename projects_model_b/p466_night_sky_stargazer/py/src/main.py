"""Night Sky Stargazer stdin/stdout command router."""
import sys
from journal import JournalLog
from lexer import ParseError, parse_int, tokenize
from metrics import format_object, report_line
from ops import OperationEngine
from registry import Repository
from search import filter_objects, leaderboard, parse_filter


def execute(tokens, engine, registry):
    """Dispatch one tokenized command and return rendered lines."""
    command, args = tokens[0].upper(), tokens[1:]
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "REGISTER":
        return ["OK REGISTERED " + engine.register(args)], False
    if command == "UPDATE":
        return ["OK UPDATED " + engine.update(args)], False
    if command == "REMOVE":
        return ["OK REMOVED " + engine.remove(args)], False
    if command == "ROLLBACK":
        if len(args) != 1:
            raise ParseError("SYNTAX")
        steps = parse_int(args[0], 0, 128)
        engine.rollback(steps)
        return [f"OK ROLLBACK {steps}"], False
    if command == "FILTER":
        selected = filter_objects(registry, parse_filter(args))
        return [f"FILTER {len(selected)}"] + [format_object(obj) for obj in selected], False
    if command == "LEADERBOARD":
        if len(args) != 1:
            raise ParseError("SYNTAX")
        limit = parse_int(args[0], 1, 128)
        selected = leaderboard(registry, limit)
        return [f"LEADERBOARD {len(selected)}"] + [format_object(obj) for obj in selected], False
    if command == "REPORT":
        if args:
            raise ParseError("SYNTAX")
        return [report_line(registry)], False
    raise ParseError("UNKNOWN_COMMAND")


def run(lines):
    """Execute a complete stream, containing protocol errors per line."""
    registry = Repository()
    engine = OperationEngine(registry, JournalLog())
    output = []
    for line in lines:
        tokens = tokenize(line)
        if not tokens:
            continue
        try:
            lines_out, stop = execute(tokens, engine, registry)
            output.extend(lines_out)
            if stop:
                break
        except ParseError as exc:
            output.append("ERR " + exc.code)
    return output


def main():
    """Read all stdin, then emit the deterministic transcript."""
    for line in run(sys.stdin):
        print(line)


if __name__ == "__main__":
    main()
