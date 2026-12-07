"""Street Racers stdin/stdout table router."""

import sys

from lexer import tokenize, parse_int, reject_extra
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import standings
from metrics import stats


def init_command(args, registry, journal):
    """Reset the world; INIT is the only command valid before initialization."""
    if reject_extra(args, ("max",)):
        return ["ERR ARG"]
    maximum = parse_int(args["max"], 1, 32) if "max" in args else 8
    if maximum is None:
        return ["ERR ARG"]
    registry.reset(maximum)
    journal.clear()
    return ["OK INIT max=%d count=0" % maximum]


def handle_line(line, world):
    """Route one command and return (output lines, should_stop)."""
    command, args, error = tokenize(line)
    if error == "BLANK":
        return [], False
    if error is not None:
        return ["ERR SYNTAX"], False
    if command in ("EXIT", "QUIT"):
        if args:
            return ["ERR ARG"], False
        return [], True
    if command == "INIT":
        lines = init_command(args, world["registry"], world["journal"])
        if lines and lines[0].startswith("OK "):
            world["ready"] = True
        return lines, False
    if not world["ready"]:
        return ["ERR STATE"], False
    if command == "REGISTER":
        return world["ops"].register(args), False
    if command == "TUNE":
        return world["ops"].tune(args), False
    if command == "RUN":
        return world["ops"].run(args), False
    if command == "UNDO":
        return world["ops"].undo(args), False
    if command == "STANDINGS":
        return standings(world["registry"], args), False
    if command == "STATS":
        return stats(world["registry"], args), False
    return ["ERR UNKNOWN"], False


def main():
    """Consume input until EOF/EXIT and print every command response."""
    registry = Registry()
    journal = JournalLog()
    world = {"registry": registry, "journal": journal, "ready": False,
             "ops": OperationEngine(registry, journal)}
    for line in sys.stdin:
        lines, stop = handle_line(line, world)
        for text in lines:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
