"""Command router and line-oriented stdin/stdout engine."""
import sys

import journal
import lexer
import metrics
import ops
import registry
import search


class CommandEngine:
    """Own the service objects and dispatch canonical domain commands."""

    def __init__(self):
        self.repository = registry.Repository()
        self.journal = journal.JournalLog()
        self.operations = ops.OperationEngine(self.repository, self.journal)

    def handle(self, tokens):
        """Handle one tokenized command; return (lines, should_stop)."""
        command = lexer.command_name(tokens[0])
        args = tokens[1:]
        if command in {"EXIT", "QUIT"}:
            return (["ERR ARG"] if args else []), True
        if command == "REGISTER":
            return [self.operations.register(args)], False
        if command == "UPDATE":
            return [self.operations.update(args)], False
        if command == "REMOVE":
            return [self.operations.remove(args)], False
        if command == "ROLLBACK":
            return [self.operations.rollback(args)], False
        if command == "FILTER":
            try:
                query = search.parse_query(args)
            except lexer.DecodeError as error:
                return ["ERR " + str(error)], False
            rows = search.select(self.repository, query)
            return ["FILTER count=%d" % len(rows)] + [
                metrics.format_row(row) for row in rows], False
        if command == "REPORT":
            return self.report(args), False
        return ["ERR UNKNOWN"], False

    def report(self, args):
        """Render aggregate statistics or one detailed track record."""
        try:
            if not args:
                if self.repository.count() == 0:
                    return ["ERR EMPTY"]
                return metrics.aggregate_lines(self.repository)
            values = lexer.parse_assignments(args)
            if set(values) != {"id"}:
                return ["ERR ARG"]
            track = self.repository.get(values["id"])
        except lexer.DecodeError as error:
            return ["ERR " + str(error)]
        if track is None:
            return ["ERR NOT_FOUND"]
        return [metrics.format_track(metrics.view(track))]


def run():
    """Consume stdin line by line, ignore blanks, and always exit cleanly."""
    engine = CommandEngine()
    for raw in sys.stdin:
        try:
            tokens = lexer.split_line(raw)
        except lexer.DecodeError as error:
            print("ERR " + str(error))
            continue
        if not tokens:
            continue
        try:
            lines, stop = engine.handle(tokens)
        except Exception:
            lines, stop = ["ERR INTERNAL"], False
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    sys.exit(run())
