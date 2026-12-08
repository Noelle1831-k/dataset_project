"""Command table and the stdin -> stdout dispatcher loop."""
import sys

import journal
import lexer
import ops
import registry

COMMANDS = {
    "INIT": "op_init",
    "PLACE": "op_place",
    "DELVE": "op_delve",
    "UNDO": "op_undo",
    "EVAL": "op_eval",
    "QUERY": "op_query",
    "STATS": "op_stats",
}


def build_engine():
    """Wire a registry and journal into one operation engine."""
    return ops.OperationEngine(registry.Registry(), journal.JournalLog())


def dispatch(engine, tokens):
    """Resolve one token row into `(lines, stop)`."""
    command = lexer.command_of(tokens)
    if command in ("EXIT", "QUIT"):
        return [], True
    method = COMMANDS.get(command)
    if method is None:
        return ["ERR UNKNOWN_CMD"], False
    handler = getattr(engine, method)
    return handler(tokens), False


def main():
    """Read lines until EOF or an explicit exit command."""
    engine = build_engine()
    for raw in sys.stdin:
        tokens = lexer.split_line(raw)
        if not tokens:
            continue
        lines, stop = dispatch(engine, tokens)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
