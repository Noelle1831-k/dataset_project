"""Table-driven command router and stdin-to-stdout session loop."""
import sys

from lexer import InputError, parse_line
from domain import DomainRuleError
from ops import OperationEngine

COMMAND_NAMES = ("INIT", "REGISTER", "ACT", "QUERY", "ROLLBACK", "REPORT", "EXIT", "QUIT")


def dispatch(engine, parsed):
    """Execute one parsed command and return (lines, should_stop)."""
    command = parsed.command
    if command not in COMMAND_NAMES:
        raise InputError("UNKNOWN_COMMAND")
    if command in ("EXIT", "QUIT"):
        if parsed.args or parsed.positionals:
            raise InputError("BAD_ARG")
        return ["BYE"], True
    if command == "ACT":
        return engine.act(parsed.args, parsed.positionals), False
    if parsed.positionals:
        raise InputError("BAD_ARG")
    if command == "INIT":
        return engine.init(parsed.args), False
    if command == "REGISTER":
        return engine.register(parsed.args), False
    if command == "QUERY":
        return engine.query(parsed.args), False
    if command == "ROLLBACK":
        return engine.rollback(parsed.args), False
    return engine.report(parsed.args), False


def run_text(source):
    """Process a complete input stream, preserving recoverable errors."""
    engine = OperationEngine()
    output = []
    for raw in source.splitlines():
        try:
            parsed = parse_line(raw)
        except InputError as error:
            output.append("ERR %s" % error.code)
            continue
        if parsed is None:
            continue
        try:
            lines, stop = dispatch(engine, parsed)
        except InputError as error:
            output.append("ERR %s" % error.code)
            continue
        except DomainRuleError as error:
            output.append("ERR %s" % error.code)
            continue
        output.extend(lines)
        if stop:
            break
    return "\n".join(output)


def main():
    """Read the full command stream once and emit deterministic output."""
    rendered = run_text(sys.stdin.read())
    if rendered:
        sys.stdout.write(rendered + "\n")


if __name__ == "__main__":
    main()
