"""Command router and stdin-to-stdout loop for Roleplay Kingdom."""
import sys

from journal import JournalLog
from lexer import LexError, expect_keys, tokenize
from metrics import MetricsCalculator, format_state
from ops import OperationEngine
from registry import Registry
from search import filter_rows, leaderboard_rows, report_lines


def dispatch(engine, journal, verb, params):
    """Route one parsed command to a domain service."""
    if verb == "REGISTER":
        return engine.register(params)
    if verb == "BUILD":
        return engine.build(params)
    if verb == "ACT":
        return engine.act(params)
    if verb == "STEP":
        return engine.step(params)
    if verb == "DIPLOMACY":
        return engine.diplomacy(params)
    if verb == "ROLLBACK":
        return engine.rollback(params)
    if verb == "QUERY":
        mode = params.get("mode")
        if mode == "state":
            expect_keys(params, ("mode",))
            return True, "", [format_state(engine.registry, engine.turns)]
        if mode == "report":
            return True, "", report_lines(engine.registry, params)
        if mode == "filter":
            return True, "", filter_rows(engine.registry, params)
        if mode == "leaderboard":
            return True, "", leaderboard_rows(engine.registry, params)
        if mode == "metrics":
            expect_keys(params, ("mode",))
            return True, "", [MetricsCalculator(engine.registry).rollup()]
        return False, "BAD_ARG", []
    return False, "SYNTAX", []


def main():
    """Run the deterministic protocol until EOF, EXIT or QUIT."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    while True:
        line = sys.stdin.readline()
        if not line:
            break
        try:
            parsed = tokenize(line)
        except LexError as exc:
            print(f"ERR {exc.code}")
            continue
        if parsed is None:
            continue
        verb, params = parsed
        if verb in ("EXIT", "QUIT"):
            if params:
                print("ERR SYNTAX")
                continue
            break
        try:
            ok, code, lines = dispatch(engine, journal, verb, params)
        except LexError as exc:
            ok, code, lines = False, exc.code, []
        if ok:
            for output in lines:
                print(output)
        else:
            print(f"ERR {code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
