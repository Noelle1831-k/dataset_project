"""Command table, filter/report adaptation and stdin-to-stdout loop."""
import sys
import lexer
import metrics
import search
from domain import KINDS
from journal import JournalLog
from registry import Registry
from ops import OperationEngine, shape


SORTS = ("id", "name", "size", "kind")
ORDERS = ("asc", "desc")


class App:
    """Wires stateless queries and stateful mutations to one registry."""
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()
        self.engine = OperationEngine(self.registry, self.journal)
        self.commands = {
            "REGISTER": self.engine.register,
            "UPDATE": self.engine.update,
            "RENAME": self.engine.rename,
            "REMOVE": self.engine.remove,
            "FILTER": self.filter_records,
            "REPORT": self.report,
            "ROLLBACK": self.engine.rollback,
        }

    def filter_records(self, fields):
        """Validate selector options and delegate the scan."""
        code = shape(fields, (), ("kind", "min", "max", "folder", "sort", "order", "limit"))
        if code:
            return [], code
        kind, code = (fields.get("kind", "all"), None)
        if kind != "all":
            kind, code = lexer.parse_enum(kind, KINDS)
            if code:
                return [], code
        folder, code = (fields.get("folder", "all"), None)
        if folder != "all":
            folder, code = lexer.parse_folder(folder)
            if code:
                return [], code
        minimum, code = (0, None)
        if "min" in fields:
            minimum, code = lexer.parse_size(fields["min"])
            if code:
                return [], code
        maximum, code = (lexer.MAX_SIZE, None)
        if "max" in fields:
            maximum, code = lexer.parse_size(fields["max"])
            if code:
                return [], code
        if minimum > maximum:
            return [], "VALUE"
        sort_key, code = (fields.get("sort", "id"), None)
        if sort_key not in SORTS:
            return [], "VALUE"
        order, code = (fields.get("order", "asc"), None)
        if order not in ORDERS:
            return [], "VALUE"
        limit, code = (20, None)
        if "limit" in fields:
            limit, code = lexer.parse_int(fields["limit"], 0, 1000)
            if code:
                return [], code
        rows, total = search.scan(self.registry.all_records(), kind,
                                  minimum, maximum, folder, sort_key, order, limit)
        return search.render_result(rows, total), None

    def report(self, fields):
        """Render grouped integer statistics without mutating state."""
        code = shape(fields, ("by",))
        if code:
            return [], code
        by = fields["by"]
        if by not in ("kind", "folder"):
            return [], "VALUE"
        buckets = metrics.group_values(self.registry.all_records(), by)
        lines = []
        files = 0
        total = 0
        for key in sorted(buckets):
            lines.append(metrics.format_group(key, buckets[key]))
            files += len(buckets[key])
            total += sum(buckets[key])
        lines.append("OK REPORT groups=%d files=%d total=%d" %
                     (len(buckets), files, total))
        return lines, None

    def execute(self, raw):
        """Handle one non-empty line and return output lines plus stop flag."""
        tokens = lexer.tokenize(raw)
        if not tokens:
            return [], False
        command = tokens[0]
        if command in ("EXIT", "QUIT"):
            return [], True
        handler = self.commands.get(command)
        if handler is None:
            return ["ERR CMD"], False
        fields, code = lexer.parse_fields(tokens[1:])
        if code:
            return ["ERR " + code], False
        lines, code = handler(fields)
        if code:
            return ["ERR " + code], False
        return lines, False


def main():
    """Drain stdin and emit a deterministic line protocol."""
    app = App()
    while True:
        raw = sys.stdin.readline()
        if not raw:
            break
        lines, stop = app.execute(raw)
        for line in lines:
            print(line)
        if stop:
            break
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
