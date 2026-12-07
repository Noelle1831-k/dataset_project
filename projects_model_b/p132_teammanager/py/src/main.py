"""Command router and stdin-to-stdout session loop."""

import sys

from domain import DomainIssue
from lexer import SyntaxIssue, parse_line
from metrics import build_report
from ops import OperationEngine


def route(engine, cmd):
    """Dispatch one parsed command, returning output lines and a stop flag."""
    if cmd.name == "EXIT":
        cmd.only(())
        return [], True
    if cmd.name == "INIT":
        return engine.init(cmd), False
    if cmd.name == "SIGN":
        return engine.sign(cmd), False
    if cmd.name == "TRAIN":
        return engine.train(cmd), False
    if cmd.name == "MATCH":
        return engine.match(cmd), False
    if cmd.name == "ROLLBACK":
        return engine.rollback(cmd), False
    if cmd.name == "REPORT":
        if not engine.state.initialized:
            raise DomainIssue("NO_INIT")
        return build_report(engine.state, cmd), False
    raise SyntaxIssue("UNKNOWN_CMD")


def main():
    """Consume commands until EXIT or EOF; protocol errors never abort."""
    engine = OperationEngine()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            command = parse_line(raw)
            lines, stop = route(engine, command)
        except (SyntaxIssue, DomainIssue) as issue:
            print("ERR %s" % issue.code)
            continue
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(main())
