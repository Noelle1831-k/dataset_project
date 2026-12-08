"""Command router and stdin-to-stdout loop for Virus Protector."""
import sys
import metrics
import search
from journal import JournalLog
from lexer import lex, parse_int
from ops import OperationEngine
from registry import Repository


def dispatch(engine, repo, tokens):
    """Route one tokenized line and return its output line(s)."""
    command = tokens[0].upper()
    args = tokens[1:]
    if command == "REGISTER":
        return [engine.register(args)]
    if command == "SCAN":
        return [engine.scan(args)]
    if command == "QUARANTINE":
        return [engine.quarantine(args)]
    if command == "ROLLBACK":
        return [engine.rollback(args)]
    if command == "FILTER":
        rows, error = search.filter_items(repo.all(), args)
        if error is not None:
            return [error]
        return [metrics.render_row(item) for item in rows] + [f"COUNT {len(rows)}"]
    if command == "LEADERBOARD":
        if len(args) != 1:
            return ["ERR ARG"]
        count = parse_int(args[0], 1, 20)
        if count is None:
            return ["ERR ARG"]
        ranked = search.top_k(repo.all(), count)
        lines = [metrics.render_rank(i + 1, item)
                 for i, item in enumerate(ranked)]
        return lines + [f"SHOWN {len(ranked)}"]
    if command == "REPORT":
        if args:
            return ["ERR ARG"]
        summary = metrics.MetricsCalculator.calculate(repo.all())
        return metrics.render_report(summary)
    return ["ERR SYNTAX"]


def run(text):
    """Execute all lines until EOF, EXIT or QUIT; produce trailing newline."""
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    output = []
    for line in text.splitlines():
        tokens = lex(line)
        if not tokens:
            continue
        if tokens[0].upper() in ("EXIT", "QUIT"):
            break
        output.extend(dispatch(engine, repo, tokens))
    return "\n".join(output) + ("\n" if output else "")


def main():
    """Consume stdin once; protocol errors still exit successfully."""
    sys.stdout.write(run(sys.stdin.read()))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
