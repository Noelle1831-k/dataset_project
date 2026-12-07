from domain import FileRecord, IssueRecord


class Registry:
    def __init__(self):
        self.files = {}
        self.issues = {}

    def add_file(self, record):
        if record.file_id in self.files:
            raise ValueError("DUP")
        self.files[record.file_id] = record

    def add_issue(self, record):
        if record.issue_id in self.issues:
            raise ValueError("DUP")
        self.issues[record.issue_id] = record

    def get_file(self, file_id):
        record = self.files.get(file_id)
        if record is None:
            raise ValueError("NOTFOUND")
        return record

    def get_issue(self, issue_id):
        record = self.issues.get(issue_id)
        if record is None:
            raise ValueError("NOTFOUND")
        return record

    def drop_issue(self, issue_id):
        if issue_id not in self.issues:
            raise ValueError("NOTFOUND")
        del self.issues[issue_id]

    def clone(self):
        copy = Registry()
        for record in self.files.values():
            copy.files[record.file_id] = FileRecord(record.file_id, record.lang, record.loc)
        for record in self.issues.values():
            copy.issues[record.issue_id] = IssueRecord(
                record.issue_id, record.file_id, record.rule, record.severity, record.line
            )
        return copy

    def issue_counts(self):
        return len(self.files), len(self.issues)
