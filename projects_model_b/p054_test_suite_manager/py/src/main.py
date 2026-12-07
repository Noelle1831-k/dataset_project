"""Command router and the stdin -> stdout protocol loop."""

import sys

import journal
import lexer
import metrics
import ops
import registry
import search


def build_engine():
    """Wire the registry, journal and operation engine together."""
    store = registry.Registry()
    log = journal.Journal()
    return ops.OperationEngine(store, log)


def handle(engine, line):
    """Execute one protocol line and return (output lines, stop flag)."""
    tokens = lexer.split_words(line)
    if not tokens:
        return [], False
    command = lexer.decode_command(tokens[0])
    if command in ("EXIT", "QUIT"):
        return [], True
    if command == "CREATE":
        return engine.create(tokens[1:]), False
    if command == "UPDATE":
        return engine.update(tokens[1:]), False
    if command == "REMOVE":
        return engine.remove(tokens[1:]), False
    if command == "ROLLBACK":
        return engine.rollback(tokens[1:]), False
    if command == "RUN":
        if len(tokens) != 2:
            return ["ERR SYNTAX"], False
        suite = tokens[1]
        cases = engine.registry.suite_cases(suite)
        if not cases:
            return ["ERR EMPTY"], False
        plan = search.run_plan(cases)
        out = []
        start = 0
        for index, case in enumerate(plan, 1):
            end = start + case.duration_ms
            out.append("RUN %d %s p=%d start=%d end=%d status=%s score=%d"
                       % (index, case.case_id, case.priority, start, end,
                          case.status, case.score()))
            start = end
        out.append(metrics.format_summary(suite, plan))
        return out, False
    if command == "FILTER":
        criteria = search.parse_filters(tokens[1:])
        hits = search.filter_cases(engine.registry, criteria)
        out = []
        for case in hits:
            out.append("CASE %s %s p=%d %s %d %d"
                       % (case.case_id, case.suite, case.priority, case.status,
                          case.duration_ms, case.score()))
        out.append("COUNT %d" % len(hits))
        return out, False
    if command == "REPORT":
        if len(tokens) != 1:
            return ["ERR SYNTAX"], False
        return metrics.format_report(engine.registry, search.suite_ranking(engine.registry)), False
    return ["ERR UNKNOWN %s" % tokens[0]], False


def main():
    """Read commands until EOF/EXIT, printing every protocol answer."""
    engine = build_engine()
    out = sys.stdout
    for line in sys.stdin:
        try:
            lines, stop = handle(engine, line)
        except (lexer.LexError, ops.OpsError) as failure:
            lines, stop = ["ERR %s" % failure.code], False
        for answer in lines:
            out.write(answer)
            out.write("\n")
        if stop:
            break
    out.flush()
    return 0


if __name__ == "__main__":
    sys.exit(main())
