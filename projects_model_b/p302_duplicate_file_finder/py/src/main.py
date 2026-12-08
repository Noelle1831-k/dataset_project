"""Command router and deterministic standard-input loop."""

import lexer
import metrics
import ops
import search
import sys


class CliRouter:
    """Route parsed lines to mutation engines and read-only views."""

    def __init__(self):
        self.engine = ops.OperationEngine()

    def execute(self, command, fields):
        """Return output lines and a stop flag for one command."""
        if command in ("INDEX", "UPDATE", "REMOVE", "ROLLBACK"):
            return self.engine.apply(command, fields), False
        if command == "REPORT":
            mode, top = metrics.prepare_report(fields)
            records = self.engine.repo.active_records()
            if mode == "stats":
                return metrics.render_stats(records), False
            return metrics.render_groups(records, top), False
        if command == "FILTER":
            criteria = search.prepare_filter(fields)
            matches = search.filter_records(self.engine.repo.active_records(), criteria)
            return metrics.render_filter(matches, criteria["limit"]), False
        if command in ("EXIT", "QUIT"):
            if fields:
                raise lexer.TokenError("ERR ARG")
            return ["BYE active=%d history=%d" % (
                len(self.engine.repo), self.engine.journal.size())], True
        raise lexer.TokenError("ERR SYNTAX")


def run(text):
    """Consume all input and return deterministic output lines."""
    router = CliRouter()
    output = []
    for raw in text.splitlines():
        if not raw.strip():
            continue
        try:
            command, fields = lexer.parse_line(raw)
            lines, stop = router.execute(command, fields)
            output.extend(lines)
            if stop:
                break
        except lexer.TokenError as exc:
            output.append(exc.code)
    return output


def main():
    """Read stdin, emit stdout, and terminate successfully."""
    text = sys.stdin.read()
    for line in run(text):
        print(line)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
