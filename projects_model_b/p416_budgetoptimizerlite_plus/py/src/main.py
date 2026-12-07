"""Table-driven stdin-to-stdout command router."""

import sys

from journal import JournalLog
from lexer import LexError, require_fields, tokenize
from ops import OperationEngine
from registry import Repository

HANDLERS = {
    "REGISTER": "register",
    "RECORD": "record",
    "UPDATE": "update",
    "REMOVE": "remove",
    "REPORT": "report",
    "RANK": "rank",
    "ROLLBACK": "rollback",
}


def dispatch(command, fields, engine):
    """Execute one command and return rendered lines plus a stop flag."""
    if command in ("EXIT", "QUIT"):
        require_fields(fields)
        return [], True
    method = HANDLERS.get(command)
    if method is None:
        raise LexError("E_SYNTAX", "command")
    return getattr(engine, method)(fields), False


def run(stdin, engine):
    """Consume lines until EOF or a valid EXIT/QUIT command."""
    for raw in stdin:
        try:
            parsed = tokenize(raw)
            if parsed is None:
                continue
            command, fields = parsed
            lines, stop = dispatch(command, fields, engine)
        except LexError as error:
            print("ERR %s" % error.code)
            continue
        for line in lines:
            print(line)
        if stop:
            break


def main():
    """Build a fresh in-memory engine and run the protocol."""
    repository = Repository()
    journal = JournalLog()
    engine = OperationEngine(repository, journal)
    run(sys.stdin, engine)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
