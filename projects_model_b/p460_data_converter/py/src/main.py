"""Standard-input command router for the converter engine."""
import sys

import journal
import lexer
import metrics
import ops
import registry
import search


def dispatch(line, engine, log):
    """Route one protocol line and return output lines plus stop flag."""
    tokens = lexer.tokenize(line)
    if not tokens:
        return [], False
    command = tokens[0].upper()
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "DEFINE" and len(tokens) == 4:
        result, rows = engine.define(tokens[1], tokens[2], tokens[3])
    elif command == "APPEND" and len(tokens) == 3:
        result, rows = engine.append(tokens[1], tokens[2])
    elif command == "CONVERT" and len(tokens) == 5:
        result, rows = engine.convert(tokens[1], tokens[2], tokens[3], tokens[4])
    elif command == "FILTER" and len(tokens) == 5:
        result, rows = search.filter_rows(engine.registry, tokens[1], tokens[2], tokens[3], tokens[4])
    elif command == "RANK" and len(tokens) == 4:
        result, rows = search.rank_rows(engine.registry, tokens[1], tokens[2], tokens[3])
    elif command == "REPORT" and len(tokens) == 3:
        result, rows = metrics.report_column(engine.registry, tokens[1], tokens[2]), []
    elif command == "ROLLBACK" and len(tokens) == 2:
        steps = lexer.parse_int(tokens[1], 1, 1024)
        if steps is None:
            result, rows = "ERR ARG", []
        elif log.empty():
            result, rows = "ERR EMPTY", []
        else:
            restored = log.rollback(engine.registry, steps)
            result = "OK ROLLBACK steps=%d restored=%d datasets=%d" % (
                steps, restored, engine.registry.count())
            rows = []
    else:
        result, rows = "ERR SYNTAX", []
    if command in ("FILTER", "RANK") and rows:
        return rows + [result], False
    return [result], False


def main():
    """Consume stdin until EOF and emit deterministic line-oriented results."""
    store = registry.Registry()
    log = journal.Journal()
    engine = ops.OperationEngine(store, log)
    for raw in sys.stdin:
        lines, stop = dispatch(raw, engine, log)
        for out in lines:
            print(out)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
