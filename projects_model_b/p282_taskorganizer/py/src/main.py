"""TaskOrganizer line-protocol CLI router."""
import sys
import lexer
import registry
import ops
import search
import metrics


def dispatch(engine, command, args):
    """Route one parsed command to its handler."""
    if command == "REGISTER":
        return [engine.register(args)], False
    if command == "UPDATE":
        return [engine.update(args)], False
    if command == "REMOVE":
        return [engine.remove(args)], False
    if command == "ROLLBACK":
        return [engine.rollback(args)], False
    if command == "FILTER":
        return search.filter_tasks(engine.registry, args), False
    if command == "LEADERBOARD":
        return search.leaderboard(engine.registry, args), False
    if command == "REPORT":
        lexer.ensure_keys(args, ())
        return [metrics.report(engine.registry)], False
    if command in ("EXIT", "QUIT"):
        if args:
            raise lexer.LexError("keys")
        return [], True
    raise lexer.LexError("command")


def main():
    """Read lines until EOF/EXIT and preserve state between commands."""
    engine = ops.OperationEngine(registry.Registry())
    for raw in sys.stdin:
        line = raw.strip()
        if not line:
            continue
        try:
            command, pairs = lexer.tokenize(line)
            lines, stop = dispatch(engine, command, pairs)
        except lexer.LexError:
            lines, stop = ["ERR SYNTAX"], False
        except Exception as error:
            code = getattr(error, "code", "SYNTAX")
            lines, stop = ["ERR %s" % code], False
        for output in lines:
            print(output)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
