"""Command table router and stdin-to-stdout process loop."""

import sys
from journal import JournalLog
from lexer import LexError, lex_line
from ops import OperationEngine
from registry import Registry


class Router:
    """Dispatches lexed commands against one engine instance."""
    def __init__(self):
        self.engine = OperationEngine(Registry(), JournalLog())

    def handle(self, line):
        lexed = lex_line(line)
        if lexed is None:
            return [], False
        command, pairs = lexed
        if command in ("EXIT", "QUIT"):
            if pairs:
                raise LexError("SYNTAX")
            return [], True
        actions = {
            "ADD": self.engine.add,
            "UPDATE": self.engine.update,
            "REMOVE": self.engine.remove,
            "PLAN": self.engine.plan,
            "FILTER": self.engine.filter,
            "REPORT": lambda fields: self.engine.report(),
            "ROLLBACK": self.engine.rollback,
        }
        action = actions.get(command)
        if action is None:
            raise LexError("COMMAND")
        return action(pairs), False


def run_stream(stream):
    """Process lines until EOF and preserve exit code zero on errors."""
    router = Router()
    for raw in stream:
        try:
            lines, stop = router.handle(raw)
        except LexError as error:
            print("ERR {}".format(error.code))
            continue
        for line in lines:
            print(line)
        if stop:
            break


if __name__ == "__main__":
    run_stream(sys.stdin)
