"""Command table router and stdin->stdout line loop."""
import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search

TABLE = {
    "ADD": (("id", "pri", "dur", "due", "tag"),),
    "UPDATE": (("id", "pri", "dur", "due", "tag"),),
    "REMOVE": (("id",),),
    "PLAN": (("budget",),),
    "FILTER": (("pri_min", "due_max", "tag"),),
    "REPORT": ((),),
    "ROLLBACK": (("steps",),),
}


def handle(engine, calculator, cmd, tokens):
    """Dispatch one decoded command, returning emitted output lines."""
    if cmd in ("EXIT", "QUIT"):
        return [], True
    if cmd not in TABLE:
        return [metrics.render_error("UNKNOWN", cmd, bool(cmd))], False
    allowed = TABLE[cmd][0]
    if cmd in ("REPORT", "EXIT"):
        if tokens:
            return [metrics.render_error("BAD_ARG", "argc " + cmd)], False
        return calculator.report_lines(engine.registry.all_tasks()), False
    values, detail = lexer.parse_pairs(tokens, allowed)
    if detail:
        return [metrics.render_error("BAD_ARG", detail)], False
    if cmd == "FILTER":
        preds, detail = search.decode_filter(values)
        if detail:
            return [metrics.render_error("BAD_ARG", detail)], False
        hits = search.filter_tasks(engine.registry.all_tasks(), preds)
        return search.render_filter(hits), False
    handler = {
        "ADD": engine.add,
        "UPDATE": engine.update,
        "REMOVE": engine.remove,
        "PLAN": engine.plan,
        "ROLLBACK": engine.rollback,
    }[cmd]
    result = handler(values)
    if not result["ok"]:
        return [metrics.render_error(result["code"], "", False)], False
    return result["lines"], False


def run(stdin):
    """Consume every input line until EOF or an explicit exit command."""
    engine = ops.OperationEngine(registry.Registry(), journal.JournalLog())
    calculator = metrics.MetricsCalculator()
    out = []
    while True:
        raw = stdin.readline()
        if not raw:
            break
        tokens = lexer.split_tokens(raw)
        if not tokens:
            continue
        cmd, rest = lexer.split_command(tokens)
        lines, stop = handle(engine, calculator, cmd, rest)
        out.extend(lines)
        if stop:
            break
    return out


def main():
    """Entry point: print all produced lines and always exit 0."""
    for line in run(sys.stdin):
        print(line)
    return 0


if __name__ == "__main__":
    sys.exit(main())
