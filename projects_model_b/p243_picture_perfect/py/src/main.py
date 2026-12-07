"""Table-driven command router and the stdin -> stdout puzzle loop."""
import sys

from journal import JournalLog
from lexer import tokenize
from metrics import (aggregates, render_error, render_filter, render_register,
                     render_remove, render_report, render_rollback, render_status)
from ops import OperationEngine
from registry import Repository
from search import filter_pieces, parse_spec


def make_mutation(engine, method, render):
    """Bind one engine mutation to its success formatter."""

    def handler(cmd):
        code, data = method(cmd)
        if code is not None:
            return [render_error(code)], False
        return [render(data)], False

    return handler


def handle_filter(repo, cmd):
    """FILTER: parse predicate, scan, sort, top-K, emit block."""
    spec, code = parse_spec(cmd)
    if code is not None:
        return [render_error(code)], False
    return render_filter(filter_pieces(repo, spec)), False


def handle_report(repo, cmd):
    """REPORT: aggregate only, no arguments allowed."""
    if cmd.args:
        return [render_error("BAD_ARG")], False
    return [render_report(aggregates(repo.pieces(), repo.counters()))], False


def handle_exit(_cmd):
    """EXIT/QUIT terminates the session cleanly."""
    return [], True


def build_table(repo, engine):
    """Command name -> handler table."""
    return {
        "REGISTER": make_mutation(engine, engine.register, render_register),
        "PLACE": make_mutation(engine, engine.place, lambda d: render_status("PLACE", d)),
        "ROTATE": make_mutation(engine, engine.rotate, lambda d: render_status("ROTATE", d)),
        "REMOVE": make_mutation(engine, engine.remove, render_remove),
        "ROLLBACK": make_mutation(engine, engine.rollback, render_rollback),
        "FILTER": lambda cmd: handle_filter(repo, cmd),
        "REPORT": lambda cmd: handle_report(repo, cmd),
        "EXIT": handle_exit,
        "QUIT": handle_exit,
    }


def run(stream):
    """Read lines until EOF/EXIT, never aborting on invalid input."""
    repo = Repository()
    journal = JournalLog()
    engine = OperationEngine(repo, journal)
    table = build_table(repo, engine)
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        cmd = tokenize(line)
        if cmd is None:
            print(render_error("SYNTAX"))
            continue
        handler = table.get(cmd.name)
        if handler is None:
            print(render_error("UNKNOWN_CMD"))
            continue
        lines, stop = handler(cmd)
        for out in lines:
            print(out)
        if stop:
            break


def main():
    """Entry point bound to standard input."""
    run(sys.stdin)


if __name__ == "__main__":
    main()
