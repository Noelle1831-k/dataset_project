"""Table-driven command router and stdin-to-stdout engine loop."""
import sys
from lexer import CliError, tokenize, require, optional
from registry import Repository
from journal import Journal
from ops import OperationEngine
from search import filter_lines
from metrics import report_lines


def route(command, fields, engine):
    """Dispatch one parsed command; return (lines, should_stop)."""
    if command == "REGISTER":
        require(fields, ["id", "title", "cat", "priority", "duration", "deadline"])
        return engine.register(fields), False
    if command == "UPDATE":
        require(fields, ["id", "key", "value"])
        return engine.update(fields), False
    if command == "REMOVE":
        require(fields, ["id"])
        return engine.remove(fields), False
    if command == "SCHEDULE":
        optional(fields, ["capacity", "category"])
        if "capacity" not in fields:
            raise CliError("BAD_ARG")
        return engine.schedule(fields), False
    if command == "FILTER":
        optional(fields, ["category", "status", "minprio"])
        return filter_lines(engine.repository.tasks(), fields), False
    if command == "REPORT":
        require(fields, [])
        return report_lines(engine.repository.tasks()), False
    if command == "ROLLBACK":
        require(fields, ["steps"])
        return engine.rollback(fields), False
    if command in ("EXIT", "QUIT"):
        require(fields, [])
        return [], True
    raise CliError("UNKNOWN_CMD")


def run(instream, outstream):
    """Consume lines until EOF or an explicit exit; never propagate errors."""
    engine = OperationEngine(Repository(), Journal())
    while True:
        line = instream.readline()
        if not line:
            break
        if not line.strip():
            continue
        try:
            parsed = tokenize(line)
            lines, stop = route(parsed[0], parsed[1], engine)
            for text in lines:
                outstream.write(text + "\n")
            if stop:
                break
        except CliError as error:
            outstream.write("ERR %s\n" % error.code)
            outstream.flush()
    return 0


if __name__ == "__main__":
    sys.exit(run(sys.stdin, sys.stdout))
