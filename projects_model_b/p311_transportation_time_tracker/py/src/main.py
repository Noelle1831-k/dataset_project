"""stdin-to-stdout transport tracker command loop."""
import sys

import journal
import lexer
import ops
import registry


def build_engine():
    """Compose repository, journal and operation service."""
    repository = registry.Registry()
    history = journal.Journal()
    return ops.OperationEngine(repository, history)


def run(stdin):
    """Route commands until EXIT, QUIT or EOF."""
    engine = build_engine()
    routes = {
        "REGISTER": engine.register,
        "UPDATE": engine.update,
        "START": engine.start,
        "COMPLETE": engine.complete,
        "REMOVE": engine.remove,
        "FILTER": engine.filter,
        "REPORT": engine.report,
        "ROLLBACK": engine.rollback,
    }
    for raw in stdin:
        command, tokens = lexer.split_line(raw)
        if command is None:
            continue
        if command in ("EXIT", "QUIT"):
            break
        fields, err = lexer.parse_fields(tokens)
        if err:
            print(err)
            continue
        handler = routes.get(command)
        if handler is None:
            print("ERR UNKNOWN command=" + command)
            continue
        lines, err = handler(fields)
        if err:
            print(err)
            continue
        for line in lines:
            print(line)
    return 0


def main():
    """Entry point with an explicit zero exit status."""
    return run(sys.stdin)


if __name__ == "__main__":
    main()
