"""stdin -> stdout command router for the subtitle translation engine."""
import sys

import metrics
import search
from journal import JournalLog
from lexer import LexError, parse_line, require, has_only
from ops import OperationEngine
from registry import Registry

STOP_WORDS = ("EXIT", "QUIT")
VERBS = ("CREATE", "TRANSLATE", "REVISE", "LOCK", "ROLLBACK",
         "FILTER", "LEADERBOARD", "REPORT")


def handle_report(engine, fields):
    """Route the two REPORT branches: single project or registry totals."""
    has_only(fields, ("id",))
    if "id" in fields:
        from lexer import parse_word
        pid = parse_word(fields["id"])
        project = engine.registry.get(pid)
        if project is None:
            raise LexError("NOTFOUND")
        return [metrics.render_project(project)]
    return [metrics.render_totals(engine.registry)]


def dispatch(engine, verb, fields):
    """Map a validated verb onto its operation or query handler."""
    if verb == "CREATE":
        return engine.create(fields)
    if verb == "TRANSLATE":
        return engine.translate(fields)
    if verb == "REVISE":
        return engine.revise(fields)
    if verb == "LOCK":
        return engine.lock(fields)
    if verb == "ROLLBACK":
        return engine.rollback(fields)
    if verb == "FILTER":
        return search.filter_projects(engine.registry, fields)
    if verb == "LEADERBOARD":
        return search.leaderboard(engine.registry, fields)
    if verb == "REPORT":
        return handle_report(engine, fields)
    raise LexError("SYNTAX")


def run(stream):
    """Read lines until EOF or an explicit stop word."""
    registry = Registry()
    journal = JournalLog()
    engine = OperationEngine(registry, journal)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            verb, fields = parse_line(line)
            if verb in STOP_WORDS:
                break
            if verb not in VERBS:
                raise LexError("SYNTAX")
            for out in dispatch(engine, verb, fields):
                print(out)
        except LexError as err:
            print("ERR %s" % err.code)
    return 0


def main():
    """CLI entry point."""
    return run(sys.stdin)


if __name__ == "__main__":
    sys.exit(main())
