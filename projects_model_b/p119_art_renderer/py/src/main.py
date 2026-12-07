"""stdin -> stdout command router for the Art_Renderer engine."""
import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


def inspect(reg, args):
    """Read-only layer probe; archived layers stay inspectable."""
    if len(args) != 1:
        return "E_ARGS", []
    key = lexer.valid_id(args[0])
    if key is None:
        return "E_ID", []
    layer = reg.find(key)
    if layer is None:
        return "E_NOT_FOUND", []
    return None, [metrics.format_layer(layer)]


def rank(reg, args):
    if len(args) != 1:
        return "E_ARGS", []
    limit = lexer.parse_int(args[0], 1, domain.RANK_MAX)
    if limit is None:
        return "E_RANGE", []
    return None, search.render_rank(reg, limit)


def dispatch(engine, tokens):
    """Map a token vector to (output lines, stop flag)."""
    name = lexer.command_name(tokens[0])
    if name in ("EXIT", "QUIT"):
        return [], True
    if name == "CREATE":
        code, lines = engine.create(tokens[1:])
    elif name == "STROKE":
        code, lines = engine.stroke(tokens[1:])
    elif name == "FILTER":
        code, lines = engine.filter(tokens[1:])
    elif name == "REMOVE":
        code, lines = engine.remove(tokens[1:])
    elif name == "ROLLBACK":
        code, lines = engine.rollback(tokens[1:])
    elif name == "INSPECT":
        code, lines = inspect(engine.registry, tokens[1:])
    elif name == "RANK":
        code, lines = rank(engine.registry, tokens[1:])
    else:
        return ["ERR E_CMD"], False
    if code is not None:
        return ["ERR " + code], False
    return lines, False


def main():
    reg = registry.Registry()
    log = journal.JournalLog()
    engine = ops.OperationEngine(reg, log)
    for line in sys.stdin:
        tokens = lexer.split_line(line)
        if not tokens:
            continue
        lines, stop = dispatch(engine, tokens)
        for text in lines:
            print(text)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
