"""Line-protocol router and stdin-to-stdout application loop."""
import sys
from domain import ANY
from journal import Journal
from lexer import (MAX_AMOUNT, MAX_ID, MAX_REGION, MAX_REP, MAX_TARGET,
                   parse_ident, parse_int, parse_kv, parse_status, tokenize)
from metrics import board_line, report_line
from ops import (apply_close, apply_goal, apply_register, apply_remove,
                 apply_update)
from registry import Registry
from search import filter_sales, leaderboard_rows


def handle(tokens, registry, journal):
    """Dispatch one tokenized command and return a single output line."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "REGISTER":
        if len(args) != 4:
            return "ERR SYNTAX"
        ident = parse_ident(args[0], MAX_ID)
        rep = parse_ident(args[1], MAX_REP)
        region = parse_ident(args[2], MAX_REGION)
        amount = parse_int(args[3], 0, MAX_AMOUNT)
        if None in (ident, rep, region, amount):
            return "ERR ARG"
        return apply_register(registry, journal, ident, rep, region, amount)
    if command == "UPDATE":
        if len(args) != 2:
            return "ERR SYNTAX"
        ident = parse_ident(args[0], MAX_ID)
        amount = parse_int(args[1], 0, MAX_AMOUNT)
        if ident is None or amount is None:
            return "ERR ARG"
        return apply_update(registry, journal, ident, amount)
    if command in ("CLOSE", "REMOVE"):
        if len(args) != 1:
            return "ERR SYNTAX"
        ident = parse_ident(args[0], MAX_ID)
        if ident is None:
            return "ERR ARG"
        if command == "CLOSE":
            return apply_close(registry, journal, ident)
        return apply_remove(registry, journal, ident)
    if command == "GOAL":
        if len(args) != 2:
            return "ERR SYNTAX"
        rep = parse_ident(args[0], MAX_REP)
        target = parse_int(args[1], 1, MAX_TARGET)
        if rep is None or target is None:
            return "ERR ARG"
        return apply_goal(registry, journal, rep, target)
    if command == "REPORT":
        if len(args) != 1:
            return "ERR SYNTAX"
        rep = parse_ident(args[0], MAX_REP)
        return "ERR ARG" if rep is None else report_line(registry, rep)
    if command == "FILTER":
        options = parse_kv(args, {"region", "status", "min", "max"})
        if options is None:
            return "ERR ARG"
        region, status = ANY, ANY
        if "region" in options:
            region = parse_ident(options["region"], MAX_REGION)
        if "status" in options:
            status = parse_status(options["status"])
        low = parse_int(options.get("min", "0"), 0, MAX_AMOUNT)
        high = parse_int(options.get("max", str(MAX_AMOUNT)), 0, MAX_AMOUNT)
        if region is None or status is None or low is None or high is None:
            return "ERR ARG"
        if low > high:
            return "ERR RANGE"
        rows = filter_sales(registry, region, status, low, high)
        if not rows:
            return "NONE count=0"
        return "\n".join("REC id={0} rep={1} region={2} status={3} amount={4}".format(
            sale.ident, sale.rep, sale.region, sale.status, sale.amount) for sale in rows)
    if command == "LEADERBOARD":
        if len(args) != 1:
            return "ERR SYNTAX"
        limit = parse_int(args[0], 1, 100)
        if limit is None:
            return "ERR ARG"
        rows = leaderboard_rows(registry, limit)
        if not rows:
            return "NONE count=0"
        return "\n".join(board_line(registry, rank, rep, revenue, deals)
                         for rank, (rep, revenue, deals) in enumerate(rows, 1))
    if command == "ROLLBACK":
        if len(args) != 1:
            return "ERR SYNTAX"
        steps = parse_int(args[0], 1, 1000)
        if steps is None:
            return "ERR ARG"
        if not journal.can_rollback(steps):
            return "ERR RANGE"
        remaining = journal.rollback(registry, steps)
        if remaining is None:
            return "ERR RANGE"
        return "OK ROLLBACK n={0} remaining={1}".format(steps, remaining)
    return "ERR CMD"


def run():
    """Consume stdin until EOF or an explicit EXIT/QUIT command."""
    registry = Registry()
    journal = Journal()
    for raw in sys.stdin:
        tokens = tokenize(raw)
        if tokens is None:
            print("ERR SYNTAX")
            continue
        if not tokens:
            continue
        command = tokens[0].upper()
        if command in ("EXIT", "QUIT"):
            if len(tokens) == 1:
                break
            print("ERR SYNTAX")
            continue
        print(handle(tokens, registry, journal))


if __name__ == "__main__":
    run()
