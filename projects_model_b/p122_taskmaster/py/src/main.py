"""TaskMaster stdin/stdout command router and session loop."""

import sys

from journal import JournalLog
from lexer import LexError, tokenize
from metrics import report
from ops import OperationEngine
from registry import Repository
from search import filter_tasks, schedule


class TaskMasterCLI:
    """Application facade binding operations, queries, and reporting."""

    def __init__(self):
        repo = Repository()
        journal = JournalLog(repo.encode_state())
        self.engine = OperationEngine(repo, journal)

    def dispatch(self, verb, args):
        """Route one parsed command to its domain service."""
        if verb == "ADD":
            return self.engine.add(args)
        if verb == "UPDATE":
            return self.engine.update(args)
        if verb == "REMOVE":
            return self.engine.remove(args)
        if verb == "ROLLBACK":
            return self.engine.rollback(args)
        if verb == "FILTER":
            return filter_tasks(self.engine.repo, args)
        if verb == "SCHEDULE":
            return schedule(self.engine.repo, args)
        if verb == "REPORT":
            return report(self.engine.repo)
        raise LexError("SYNTAX")


def main():
    """Run the line-protocol engine until EOF or an explicit EXIT."""
    cli = TaskMasterCLI()
    for raw in sys.stdin:
        if not raw.strip():
            continue
        try:
            verb, args = tokenize(raw)
            if verb in ("EXIT", "QUIT"):
                return 0
            print(cli.dispatch(verb, args))
        except LexError as error:
            print(f"ERR {error.code}")
        except (ValueError, KeyError):
            print("ERR SYNTAX")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
