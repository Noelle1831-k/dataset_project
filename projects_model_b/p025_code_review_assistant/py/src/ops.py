from domain import build_file, build_issue, change_line, change_severity, WEIGHTS
from journal import JournalLog
from lexer import only_keys, optional, parse_int, required
from registry import Registry


class OperationEngine:
    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def register(self, args):
        only_keys(args, {"file", "lang", "loc"})
        record = build_file(required(args, "file"), required(args, "lang"), required(args, "loc"))
        self.registry.add_file(record)
        rev = self.journal.commit(self.registry)
        return [f"OK REGISTER file={record.file_id} open=0 risk=0 rev={rev}"]

    def raise_issue(self, args):
        only_keys(args, {"issue", "file", "rule", "severity", "line"})
        file_id = required(args, "file")
        source = self.registry.get_file(file_id)
        record = build_issue(
            required(args, "issue"), file_id, required(args, "rule"),
            required(args, "severity"), required(args, "line"), source.loc,
        )
        self.registry.add_issue(record)
        rev = self.journal.commit(self.registry)
        return [f"OK RAISE issue={record.issue_id} file={file_id} weight={record.weight} rev={rev}"]

    def amend(self, args):
        only_keys(args, {"issue", "severity", "line"})
        issue_id = required(args, "issue")
        if "severity" not in args and "line" not in args:
            raise ValueError("ARG")
        record = self.registry.get_issue(issue_id)
        source = self.registry.get_file(record.file_id)
        if "severity" in args:
            record.severity = change_severity(args["severity"])
        if "line" in args:
            record.line = change_line(args["line"], source.loc)
        rev = self.journal.commit(self.registry)
        return [f"OK AMEND issue={issue_id} severity={record.severity} line={record.line} rev={rev}"]

    def remove(self, args):
        only_keys(args, {"issue"})
        issue_id = required(args, "issue")
        self.registry.drop_issue(issue_id)
        rev = self.journal.commit(self.registry)
        return [f"OK REMOVE issue={issue_id} rev={rev}"]

    def rollback(self, args):
        only_keys(args, {"rev"})
        target = parse_int(required(args, "rev"), 0, 1000000)
        restored = self.journal.restore(target)
        self.registry = restored
        rev = self.journal.commit(self.registry)
        return [f"OK ROLLBACK target={target} rev={rev}"]
