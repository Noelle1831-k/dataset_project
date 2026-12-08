import sys

import lexer
import domain
import search
import metrics
from ops import OperationEngine


MUTATORS = {"DEFINE", "UPDATE", "REMOVE", "ROLLBACK"}


def dispatch(engine, command, fields):
    if command not in lexer.COMMANDS:
        raise lexer.LexError("UNKNOWN")
    if command == "DEFINE":
        return engine.define(fields)
    if command == "UPDATE":
        return engine.update(fields)
    if command == "REMOVE":
        return engine.remove(fields)
    if command == "ROLLBACK":
        return engine.rollback(fields)
    if command == "FILTER":
        return search.filter_rows(engine.reg, fields)
    if command == "RANK":
        return search.rank_rows(engine.reg, fields)
    if command == "REPORT":
        lexer.require_fields(fields, ())
        return metrics.render_metrics(engine.reg)
    raise lexer.LexError("UNKNOWN")


def run(stream):
    engine = OperationEngine()
    for raw in stream:
        line = raw.strip()
        if not line:
            continue
        try:
            parsed = lexer.tokenize(line)
            if parsed is None:
                continue
            command, fields = parsed
            if command in ("EXIT", "QUIT"):
                lexer.require_fields(fields, ())
                break
            lines = dispatch(engine, command, fields)
            for text in lines:
                sys.stdout.write(text + "\n")
        except lexer.LexError as error:
            sys.stdout.write("ERR %s\n" % error.code)
        except domain.DomainError as error:
            sys.stdout.write("ERR %s\n" % error.code)
    return 0


def main():
    return run(sys.stdin)


if __name__ == "__main__":
    raise SystemExit(main())
