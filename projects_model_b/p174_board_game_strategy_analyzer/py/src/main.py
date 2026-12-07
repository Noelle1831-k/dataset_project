"""Board Game Strategy Analyzer: stdin/stdout command router."""
import sys
from lexer import CliError, as_int, parse_line, require
from registry import Registry
from journal import JournalLog
from ops import OperationEngine
from search import filter_items, row_text, top_k
from metrics import report_line
class Application:
    """Owns the repository, journal and operation facade."""
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.ops = OperationEngine(self.registry, self.journal)
    def execute(self, line):
        """Return response lines and a stop flag."""
        verb, fields = parse_line(line)
        if verb is None:
            return [], False
        if verb in ("EXIT", "QUIT"):
            return [], True
        if verb == "REGISTER":
            return self.ops.register(fields), False
        if verb == "UPDATE":
            return self.ops.update(fields), False
        if verb == "REMOVE":
            return self.ops.remove(fields), False
        if verb == "ROLLBACK":
            return self.ops.rollback(fields), False
        if verb == "FILTER":
            if "id" in fields:
                require(fields, ("id",))
                return self.ops.detail(fields), False
            require(fields, ("archetype",))
            if self.registry.count() == 0:
                raise CliError("ERR EMPTY")
            rows = filter_items(self.registry.all(), fields["archetype"].upper())
            return [f"OK FILTERED {len(rows)}"] + [row_text(x) for x in rows], False
        if verb == "LEADERBOARD":
            require(fields, ("k",))
            if self.registry.count() == 0:
                raise CliError("ERR EMPTY")
            k = as_int(fields["k"])
            if k <= 0:
                raise CliError("ERR ARG")
            rows = top_k(self.registry.all(), k)
            return [f"OK LEADERBOARD {len(rows)}"] + [f"{i + 1} {row_text(x)}" for i, x in enumerate(rows)], False
        if verb == "REPORT":
            require(fields, ())
            if self.registry.count() == 0:
                raise CliError("ERR EMPTY")
            return [report_line(self.registry.all())], False
        raise CliError("ERR UNKNOWN")
def run_lines(lines):
    """Execute a sequence of lines and collect all output."""
    app, output = Application(), []
    for line in lines:
        try:
            rows, stop = app.execute(line)
        except CliError as exc:
            rows, stop = [exc.code], False
        output.extend(rows)
        if stop:
            break
    return output
def main():
    output = run_lines(sys.stdin.read().splitlines())
    if output:
        sys.stdout.write("\n".join(output) + "\n")
if __name__ == "__main__":
    main()
