"""Command router and pure stdin -> stdout CLI loop."""
import os
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))

import domain
import lexer
from ops import OperationEngine

ID_LIMIT = 16
PHASE_LIMIT = 12


def dispatch(engine, cmd, pairs):
    """Route one parsed command; return (output_lines, should_stop)."""
    if cmd in ("EXIT", "QUIT"):
        lexer.check_keys(pairs, set(), ())
        return ["BYE timers=%d" % engine.registry.size()], True
    if cmd == "REGISTER":
        order = ("id", "phase", "turns", "budget", "alert")
        lexer.check_keys(pairs, order, order)
        ident = lexer.parse_name(pairs, "id", ID_LIMIT)
        phase = lexer.parse_name(pairs, "phase", PHASE_LIMIT)
        turns = lexer.parse_int(pairs, "turns", 1, 99)
        budget = lexer.parse_int(pairs, "budget", 1, 86400)
        alert = lexer.parse_int(pairs, "alert", 1, budget)
        return engine.register(ident, phase, turns, budget, alert), False
    if cmd == "TICK":
        lexer.check_keys(pairs, {"id", "sec"}, ("id", "sec"))
        ident = lexer.parse_name(pairs, "id", ID_LIMIT)
        return engine.tick(ident, lexer.parse_int(pairs, "sec", 1, 86400)), False
    if cmd == "HOLD":
        lexer.check_keys(pairs, {"id"}, ("id",))
        return engine.hold(lexer.parse_name(pairs, "id", ID_LIMIT)), False
    if cmd == "RESUME":
        lexer.check_keys(pairs, {"id"}, ("id",))
        return engine.resume(lexer.parse_name(pairs, "id", ID_LIMIT)), False
    if cmd == "NEXT":
        lexer.check_keys(pairs, {"id"}, ("id",))
        return engine.next_turn(lexer.parse_name(pairs, "id", ID_LIMIT)), False
    if cmd == "ROLLBACK":
        lexer.check_keys(pairs, {"n"}, ("n",))
        return engine.rollback(lexer.parse_int(pairs, "n", 1, 10000)), False
    if cmd == "FILTER":
        lexer.check_keys(pairs, {"phase", "state", "alert"}, ())
        phase = None
        if "phase" in pairs:
            phase = lexer.parse_name(pairs, "phase", PHASE_LIMIT)
        state = None
        if "state" in pairs:
            state = pairs["state"].upper()
            if state not in domain.STATES:
                raise lexer.LexError("ARG", "state=" + pairs["state"])
        band = None
        if "alert" in pairs:
            band = pairs["alert"].lower()
            if band not in ("yes", "no"):
                raise lexer.LexError("ARG", "alert=" + pairs["alert"])
        return engine.filter(phase, state, band), False
    if cmd == "RANK":
        lexer.check_keys(pairs, {"k", "phase"}, ())
        limit = lexer.parse_int(pairs, "k", 1, 50) if "k" in pairs else 10
        phase = None
        if "phase" in pairs:
            phase = lexer.parse_name(pairs, "phase", PHASE_LIMIT)
        return engine.rank(limit, phase), False
    if cmd == "REPORT":
        lexer.check_keys(pairs, {"id"}, ("id",))
        return engine.report(lexer.parse_name(pairs, "id", ID_LIMIT)), False
    if cmd == "STATS":
        lexer.check_keys(pairs, set(), ())
        return engine.stats(), False
    raise lexer.LexError("SYNTAX", "cmd=" + cmd)


def run(stream, out):
    """Consume protocol lines until EXIT, QUIT, or EOF."""
    engine = OperationEngine()
    for raw in stream:
        line = lexer.clean_line(raw)
        if line is None:
            continue
        try:
            cmd, pairs = lexer.tokenize(line)
            lines, stop = dispatch(engine, cmd, pairs)
            for text in lines:
                out.write(text + "\n")
            if stop:
                break
        except lexer.LexError as err:
            text = "ERR %s" % err.code
            if err.detail:
                text += " " + err.detail
            out.write(text + "\n")
    return 0


def main():
    """Script entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
