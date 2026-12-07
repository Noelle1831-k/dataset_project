"""Command table router and the stdin-to-stdout protocol loop."""

import sys

from journal import JournalLog
from lexer import parse_int, render_err, valid_id, valid_name, tokenize
from metrics import format_filter, format_report, summarize
from ops import OperationEngine
from registry import Repository
from search import filter_observations, validate_filter_op

MUTATING = ("REGISTER", "APPEND", "UPDATE", "REMOVE", "ROLLBACK")


class CommandRouter:
    """Dispatches parsed tokens against the shared engine state."""

    __slots__ = ("repo", "journal", "engine", "handlers")

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.repo, self.journal)
        self.handlers = {
            "REGISTER": self.engine.register,
            "APPEND": self.engine.append,
            "UPDATE": self.engine.update,
            "REMOVE": self.engine.remove,
            "ROLLBACK": self.engine.rollback,
        }

    def dispatch(self, cmd, args):
        """Return output lines and whether the stream should stop."""
        if cmd in ("EXIT", "QUIT"):
            if args:
                return [render_err("ARGS")], False
            return [], True
        handler = self.handlers.get(cmd)
        if handler is not None:
            return handler(args), False
        if cmd == "FILTER":
            return self.handle_filter(args), False
        if cmd == "REPORT":
            return self.handle_report(args), False
        return [render_err("CMD")], False

    def handle_filter(self, args):
        """Validate and execute FILTER <id> <op> <value> [tag]."""
        if len(args) not in (3, 4):
            return [render_err("ARGS")]
        dataset_id, op, raw_value = args[0], args[1], args[2]
        tag = args[3] if len(args) == 4 else None
        if not valid_id(dataset_id):
            return [render_err("ID")]
        if not validate_filter_op(op):
            return [render_err("OP")]
        threshold = parse_int(raw_value)
        if threshold is None:
            return [render_err("NUMBER")]
        if tag is not None and not valid_id(tag):
            return [render_err("TAG")]
        dataset = self.repo.get(dataset_id)
        if dataset is None:
            return [render_err("NO_DATASET")]
        matches = filter_observations(dataset, op, threshold, tag)
        return format_filter(matches)

    def handle_report(self, args):
        """Validate and execute REPORT <id>."""
        if len(args) != 1:
            return [render_err("ARGS")]
        dataset_id = args[0]
        if not valid_id(dataset_id):
            return [render_err("ID")]
        dataset = self.repo.get(dataset_id)
        if dataset is None:
            return [render_err("NO_DATASET")]
        return [format_report(dataset_id, summarize(dataset))]


def process_lines(lines):
    """Consume an iterable of protocol lines into output lines."""
    router = CommandRouter()
    output = []
    for raw in lines:
        parsed = tokenize(raw)
        if not parsed:
            continue
        cmd, args = parsed[0], parsed[1:]
        try:
            lines_out, stop = router.dispatch(cmd, args)
        except Exception:
            lines_out, stop = [render_err("INTERNAL")], False
        output.extend(lines_out)
        if stop:
            break
    return output


def main():
    """Run the deterministic protocol over standard input."""
    output = process_lines(sys.stdin)
    if output:
        sys.stdout.write("\n".join(output) + "\n")


if __name__ == "__main__":
    main()
