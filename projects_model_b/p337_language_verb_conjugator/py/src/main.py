"""stdin/stdout command router for the verb conjugator."""
import sys

import domain
import journal
import lexer
import metrics
import ops
import registry
import search


class CommandLoop:
    """Owns the live services and dispatches one line at a time."""

    def __init__(self):
        self.registry = registry.Registry()
        self.journal = journal.JournalLog()
        self.engine = ops.OperationEngine(self.registry, self.journal)
        self.searcher = search.SearchService(self.registry)
        self.metrics = metrics.MetricsCalculator(self.registry, self.journal)

    def dispatch(self, line):
        """Return output lines and a stop flag for one input line."""
        try:
            command, pairs = lexer.split_command(line)
            if command in ("EXIT", "QUIT"):
                lexer.require(pairs, ())
                return [], True
            if command == "REGISTER":
                _, lines = self.engine.register(pairs)
                return lines, False
            if command == "CONJUGATE":
                _, lines = self.engine.conjugate(pairs)
                return lines, False
            if command == "UPDATE":
                _, lines = self.engine.update(pairs)
                return lines, False
            if command == "REMOVE":
                _, lines = self.engine.remove(pairs)
                return lines, False
            if command == "ROLLBACK":
                lexer.require(pairs, ())
                _, message = self.journal.rollback(self.registry)
                return [message], False
            if command == "REPORT":
                lexer.require(pairs, ())
                return self.metrics.report(), False
            if command == "SEARCH":
                return self.searcher.handle(pairs), False
            return ["ERR SYNTAX"], False
        except lexer.LexError as error:
            return ["ERR " + error.code], False
        except Exception:
            return ["ERR STATE"], False

    def run(self):
        """Consume stdin until EOF or an explicit exit command."""
        for raw in sys.stdin:
            if not raw.strip():
                continue
            lines, stop = self.dispatch(raw)
            for line in lines:
                print(line)
            if stop:
                break


def main():
    """Process entry point."""
    CommandLoop().run()
    return 0


if __name__ == "__main__":
    sys.exit(main())
