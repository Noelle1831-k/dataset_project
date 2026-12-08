"""Table-driven command router and stdin/stdout loop."""
import sys

import lexer
import ops

STOP_WORDS = ("EXIT", "QUIT")


def build_table(engine):
    """Bind every protocol verb to its engine method."""
    return {
        "REGISTER": engine.register,
        "UPDATE": engine.update,
        "CONTAIN": engine.contain,
        "FILTER": engine.filter,
        "INSPECT": engine.inspect,
        "ROLLBACK": engine.rollback,
        "REPORT": engine.report,
    }


def run(stream, out):
    """Consume lines until EOF or an explicit stop verb."""
    engine = ops.OperationEngine()
    table = build_table(engine)
    for line in stream:
        command, fields, err = lexer.split_line(line)
        if err:
            out.write(err + "\n")
            continue
        if not command:
            continue
        if command in STOP_WORDS:
            if fields:
                out.write("ERR BAD_ARG\n")
                continue
            break
        handler = table.get(command)
        if handler is None:
            out.write("ERR UNKNOWN_COMMAND\n")
            continue
        for rendered in handler(fields):
            out.write(rendered + "\n")
    return 0


def main():
    """Entry point."""
    return run(sys.stdin, sys.stdout)


if __name__ == "__main__":
    sys.exit(main())
