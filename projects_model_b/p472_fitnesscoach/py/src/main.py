"""Command table and stdin -> stdout protocol loop."""
import sys
import journal
import lexer
import metrics
import ops
import registry
import search


def cmd_report(engine, pairs):
    lexer.require(pairs, ("id",))
    ident = lexer.as_id(pairs, "id")
    client = engine.registry.clients.get(ident)
    if client is None:
        raise lexer.CliError("NOT_FOUND")
    return [metrics.report(client)]


def cmd_search(engine, pairs):
    return search.render_search(engine.registry, pairs)


def cmd_board(engine, pairs):
    return search.render_board(engine.registry, pairs)


def cmd_rollback(engine, pairs):
    lexer.require(pairs, ())
    return engine.rollback()


TABLE = {
    "REGISTER": lambda engine, pairs: engine.register(pairs),
    "ADDEX": lambda engine, pairs: engine.add_exercise(pairs),
    "REMOVEEX": lambda engine, pairs: engine.remove_exercise(pairs),
    "PLAN": lambda engine, pairs: engine.plan(pairs),
    "LOG": lambda engine, pairs: engine.log(pairs),
    "REPORT": cmd_report,
    "SEARCH": cmd_search,
    "BOARD": cmd_board,
    "ROLLBACK": cmd_rollback,
}


def build_engine():
    """Fresh isolated engine: registry plus snapshot journal."""
    return ops.OperationEngine(registry.Registry(), journal.JournalLog())


def run(stream=None):
    """Consume protocol lines, printing results and ERR codes; always returns 0."""
    engine = build_engine()
    source = stream if stream is not None else sys.stdin
    for raw in source:
        line = raw.strip()
        if not line:
            continue
        try:
            parsed = lexer.lex_line(line)
            if parsed is None:
                continue
            command, pairs = parsed
            if command in ("EXIT", "QUIT"):
                return 0
            handler = TABLE.get(command)
            if handler is None:
                raise lexer.CliError("UNKNOWN_CMD")
            for output in handler(engine, pairs):
                print(output)
        except lexer.CliError as err:
            print(f"ERR {err.code}")
    return 0


if __name__ == "__main__":
    raise SystemExit(run())
