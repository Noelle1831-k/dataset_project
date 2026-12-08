"""Command router and stdin-to-stdout session loop."""
import sys
from domain import FIELD_LIMITS, SEARCH_OPS, field_value
from journal import JournalLog
from lexer import parse_choice, parse_int, tokenize
from metrics import report_lines
from ops import OperationEngine
from registry import Registry
from search import filter_planets, leaderboard

SEARCH_FIELDS = tuple(FIELD_LIMITS) + ("score",)


def handle_search(tokens, registry):
    """Handle FILTER and LEADERBOARD formatting."""
    if tokens[0] == "FILTER":
        if len(tokens) != 4:
            return "ERR ARG"
        field_ok, field = parse_choice(tokens[1], SEARCH_FIELDS)
        op_ok, op = parse_choice(tokens[2], SEARCH_OPS)
        if not field_ok or not op_ok:
            return "ERR SYNTAX"
        ok, value, error = parse_int(tokens[3], 0, 2000)
        if not ok:
            return "ERR " + error
        rows = filter_planets(registry, field, op, value)
        line = "OK FILTER %d" % len(rows)
        for planet in rows:
            line += " " + planet.pid
        return line
    if len(tokens) != 3:
        return "ERR ARG"
    field_ok, field = parse_choice(tokens[1], SEARCH_FIELDS)
    if not field_ok:
        return "ERR SYNTAX"
    ok, limit, error = parse_int(tokens[2], 1, 20)
    if not ok:
        return "ERR " + error
    rows = leaderboard(registry, field, limit)
    line = "OK LEADERBOARD %d" % len(rows)
    for planet in rows:
        line += " %s=%d" % (planet.pid, field_value(planet, field))
    return line


def dispatch(tokens, engine, registry):
    """Route one token sequence; return a line and whether to stop."""
    command = tokens[0]
    if command in ("EXIT", "QUIT"):
        return "", True
    if command == "REGISTER":
        return engine.register(tokens), False
    if command == "UPGRADE":
        return engine.upgrade(tokens), False
    if command == "REMOVE":
        return engine.remove(tokens), False
    if command == "ROLLBACK":
        return engine.rollback(tokens), False
    if command in ("FILTER", "LEADERBOARD"):
        return handle_search(tokens, registry), False
    if command == "REPORT":
        if len(tokens) != 1:
            return "ERR ARG", False
        return report_lines(registry), False
    return "ERR COMMAND", False


def run():
    """Consume commands until EOF or an explicit exit."""
    registry = Registry()
    journal = JournalLog(registry)
    engine = OperationEngine(registry, journal)
    for raw in sys.stdin:
        tokens = tokenize(raw.strip())
        if not tokens:
            continue
        output, stop = dispatch(tokens, engine, registry)
        if output:
            if isinstance(output, list):
                for line in output:
                    print(line)
            else:
                print(output)
        if stop:
            break


if __name__ == "__main__":
    run()
