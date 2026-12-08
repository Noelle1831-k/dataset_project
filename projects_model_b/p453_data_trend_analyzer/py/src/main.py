"""Command table router and stdin-to-stdout session loop."""

import sys

import lexer
import metrics
import search
from journal import JournalLog
from ops import OperationEngine
from registry import Registry


def build_engine():
    """Compose repository, journal and operation service."""
    return OperationEngine(Registry(), JournalLog())


def dispatch(engine, tokens):
    """Route one tokenized command and return its output line."""
    cmd = tokens[0]
    if cmd == "REGISTER":
        return engine.register(tokens[1], tokens[2])
    if cmd == "APPEND":
        period = lexer.parse_int(tokens[2], lexer.PERIOD_MIN, lexer.PERIOD_MAX)
        value = lexer.parse_int(tokens[3], lexer.VALUE_MIN, lexer.VALUE_MAX)
        if period is None or value is None:
            return "ERR BADINT"
        return engine.append(tokens[1], period, value)
    if cmd == "REMOVE":
        if len(tokens) == 2:
            return engine.remove(tokens[1], None)
        period = lexer.parse_int(tokens[2], lexer.PERIOD_MIN, lexer.PERIOD_MAX)
        if period is None:
            return "ERR BADINT"
        return engine.remove(tokens[1], period)
    if cmd == "TREND":
        window = 0
        if len(tokens) == 3:
            window = lexer.parse_int(tokens[2], 2, lexer.WINDOW_MAX)
            if window is None:
                return "ERR BADINT"
        return engine.trend(tokens[1], window)
    if cmd == "RANK":
        metric = tokens[1].lower()
        if metric not in search.METRICS:
            return "ERR ARG"
        topk = 5
        if len(tokens) == 3:
            topk = lexer.parse_int(tokens[2], lexer.TOPK_MIN, lexer.TOPK_MAX)
            if topk is None:
                return "ERR BADINT"
        view = engine.snapshot()
        ranked = search.rank_series(view.all_series(), metric, topk)
        lines = search.render_rank(ranked, metric)
        return "\n".join(lines)
    if cmd == "REPORT":
        series = engine.registry.get(tokens[1])
        if series is None:
            return "ERR NOTFOUND"
        return metrics.render_report(series)
    if cmd == "ROLLBACK":
        steps = lexer.parse_int(tokens[1], 0, 1000000)
        if steps is None:
            return "ERR BADINT"
        return engine.rollback(steps)
    return "ERR CMD"


def run_session(stream):
    """Consume input lines until EOF, EXIT or QUIT."""
    engine = build_engine()
    for raw in stream:
        tokens = lexer.tokenize(raw)
        if tokens is None:
            print("ERR SYNTAX")
            continue
        if not tokens:
            continue
        shape_error = lexer.check_shape(tokens)
        if shape_error is not None:
            print(shape_error)
            continue
        if tokens[0] in ("EXIT", "QUIT"):
            break
        print(dispatch(engine, tokens))
    return 0


def main():
    """Program entry point."""
    return run_session(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
