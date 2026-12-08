"""Speed Racer stdin/stdout command router and journal-aware CLI loop."""
import sys

from journal import Journal
from lexer import parse_int, parse_line, require_keys, valid_id
from metrics import report_lines
from ops import race, register, tune
from registry import Registry
from search import filter_rows, leaderboard

ARITY = {
    "REGISTER": (("id", "vehicle", "speed", "accel", "handling"), ()),
    "TUNE": (("id", "setup"), ()),
    "RACE": (("track", "weather"), ()),
    "FILTER": ((), ("vehicle", "min_speed")),
    "LEADERBOARD": (("top",), ()),
    "REPORT": (("id",), ()),
    "ROLLBACK": (("steps",), ()),
}


def dispatch(reg, journal, verb, args):
    """Return output lines and whether a successful mutation was journaled."""
    if verb == "REGISTER":
        before = reg.snapshot()
        lines = register(reg, args)
        if lines[0].startswith("OK "):
            journal.record(verb, reg, before)
        return lines
    if verb == "TUNE":
        before = reg.snapshot()
        lines = tune(reg, args)
        if lines[0].startswith("OK "):
            journal.record(verb, reg, before)
        return lines
    if verb == "RACE":
        before = reg.snapshot()
        lines = race(reg, args)
        if lines[0].startswith("RACE "):
            journal.record(verb, reg, before)
        return lines
    if verb == "FILTER":
        return filter_rows(reg, args)
    if verb == "LEADERBOARD":
        if not require_keys(args, ("top",)):
            return ["ERR SYNTAX"]
        top = parse_int(args.get("top"), 1, 20)
        return leaderboard(reg, top) if top is not None else ["ERR ARG"]
    if verb == "REPORT":
        if not require_keys(args, ("id",)):
            return ["ERR SYNTAX"]
        racer_id = valid_id(args.get("id"))
        return report_lines(reg, racer_id) if racer_id else ["ERR ARG"]
    if verb == "ROLLBACK":
        if not require_keys(args, ("steps",)):
            return ["ERR SYNTAX"]
        steps = parse_int(args.get("steps"), 1, 64)
        if steps is None:
            return ["ERR ARG"]
        if journal.size() == 0:
            return ["ERR EMPTY"]
        restored = journal.rollback(reg, steps)
        if restored is None:
            return ["ERR ARG"]
        return ["OK ROLLBACK {} restored={}".format(steps, restored)]
    return ["ERR UNKNOWN"]


def main():
    reg = Registry()
    journal = Journal()
    for line in sys.stdin:
        command, error = parse_line(line)
        if error is not None:
            print("ERR " + error)
            continue
        if command is None:
            continue
        if command.verb in ("EXIT", "QUIT"):
            break
        pair = ARITY.get(command.verb)
        if pair is None:
            print("ERR UNKNOWN")
            continue
        if not require_keys(command.args, pair[0], pair[1]):
            print("ERR SYNTAX")
            continue
        for output in dispatch(reg, journal, command.verb, command.args):
            print(output)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
