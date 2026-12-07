"""Command router and the stdin -> stdout line-protocol loop."""

import sys

import domain
import lexer
import metrics
import search
from journal import JournalLog
from ops import OperationEngine
from registry import Registry


def handle_filter(engine, args):
    """Validate FILTER arguments and render the ranked result block."""
    if not domain.is_mode(args[0]):
        return [metrics.err_bad_arg("mode")]
    low = 0
    high = lexer.MAX_BPS
    if len(args) >= 2:
        try:
            low = lexer.decode_int(args[1], 0, lexer.MAX_BPS)
        except lexer.LexError:
            return [metrics.err_bad_arg("min_bps")]
    if len(args) == 3:
        try:
            high = lexer.decode_int(args[2], 0, lexer.MAX_BPS)
        except lexer.LexError:
            return [metrics.err_bad_arg("max_bps")]
    if low > high:
        return [metrics.err_bad_arg("range")]
    rows = search.filter_envelopes(engine.registry.items(), args[0], low, high)
    lines = ["OK FILTER mode=%s min=%d max=%d count=%d" % (args[0], low, high, len(rows))]
    for env in rows:
        lines.append("ROW id=%s limit=%d spent=%d util=%d status=%s" % (
            env.ident, env.limit, env.spent, env.util_bps(), env.status()))
    return lines


def handle_rollback(engine, args):
    """Undo N mutations by replaying saved snapshots."""
    try:
        steps = lexer.decode_int(args[0], 1, 1000)
    except lexer.LexError:
        return [metrics.err_bad_arg("steps")]
    envelopes, alerts, ok = engine.journal.rollback(steps)
    if not ok:
        return ["ERR ROLLBACK_RANGE %d" % steps]
    engine.registry.load(envelopes)
    engine.alerts = alerts
    return ["OK ROLLBACK steps=%d envelopes=%d depth=%d" % (
        steps, len(envelopes), engine.journal.depth())]


def dispatch(engine, head, args):
    """Route one tokenised command; return (lines, should_stop)."""
    if not lexer.is_known(head):
        return [metrics.err_unknown(head)], False
    if not lexer.arity_ok(head, len(args)):
        return [metrics.err_syntax(lexer.USAGE.get(head, head))], False
    if head == "REGISTER":
        return engine.register(args[0], args[1]), False
    if head == "SPEND":
        return engine.spend(args[0], args[1]), False
    if head == "ADJUST":
        return engine.adjust(args[0], args[1]), False
    if head == "REMOVE":
        return engine.remove(args[0]), False
    if head == "ROLLBACK":
        return handle_rollback(engine, args), False
    if head == "FILTER":
        return handle_filter(engine, args), False
    if head == "REPORT":
        return metrics.build_report(engine.registry, engine.alerts), False
    return [], True


def run(stream):
    """Consume commands until EOF or an explicit EXIT/QUIT."""
    engine = OperationEngine(Registry(), JournalLog())
    for raw in stream:
        text = raw.strip()
        if not text:
            continue
        tokens = lexer.split_tokens(text)
        if not tokens:
            continue
        lines, stop = dispatch(engine, tokens[0], tokens[1:])
        for line in lines:
            print(line)
        if stop:
            break
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
