"""BreachAlert stdin/stdout protocol router and engine loop."""
import sys
import lexer
import metrics
import search
from ops import OperationEngine


def render(engine, parts):
    """Dispatch one tokenized command and return (output lines, stop flag)."""
    command = parts[0]
    if command in ("EXIT", "QUIT"):
        return ([], True)
    if command == "REGISTER":
        result = engine.register(parts)
        if result[0] == "ERR":
            return (["ERR " + result[1]], False)
        finding = result[2]
        return ([("OK REGISTER id={} score={} status={} alert={}").format(
            finding.ident, finding.score, finding.status, finding.alert)], False)
    if command == "UPDATE":
        result = engine.update(parts)
        if result[0] == "ERR":
            return (["ERR " + result[1]], False)
        finding = result[2]
        return ([("OK UPDATE id={} score={} status={} alert={}").format(
            finding.ident, finding.score, finding.status, finding.alert)], False)
    if command == "REMOVE":
        result = engine.remove(parts)
        if result[0] == "ERR":
            return (["ERR " + result[1]], False)
        return (["OK REMOVE id=" + result[2].ident], False)
    if command == "ROLLBACK":
        result = engine.rollback(parts)
        if result[0] == "ERR":
            return (["ERR " + result[1]], False)
        return ([("OK ROLLBACK steps={} total={}").format(
            result[2], len(engine.journal))], False)
    if command == "FILTER":
        predicates, error = search.parse_filters(parts[1:])
        if error is not None:
            return (["ERR " + error], False)
        rows = search.filter_findings(engine.registry, predicates)
        lines = ["RESULT count={}".format(len(rows))]
        for finding in rows:
            lines.append(metrics.finding_row(finding))
        return (lines, False)
    if command == "LEADERBOARD":
        if len(parts) > 2:
            return (["ERR SYNTAX"], False)
        top = 5
        if len(parts) == 2:
            parsed = lexer.parse_int(parts[1])
            if parsed is None or parsed < 1 or parsed > 100:
                return (["ERR ARG"], False)
            top = parsed
        ranked = search.leaderboard(engine.registry, top)
        lines = ["BOARD count={}".format(len(ranked))]
        for position, finding in enumerate(ranked, 1):
            lines.append("RANK pos={} id={} score={} severity={}".format(
                position, finding.ident, finding.score, finding.severity))
        return (lines, False)
    if command == "REPORT":
        if len(parts) != 1:
            return (["ERR SYNTAX"], False)
        return (metrics.report_lines(engine.registry), False)
    return (["ERR COMMAND"], False)


def main():
    """Consume lines until EOF or an explicit exit command."""
    engine = OperationEngine()
    for raw_line in sys.stdin:
        parts = lexer.tokenize(raw_line)
        if not parts:
            continue
        lines, stop = render(engine, parts)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
