"""Stateful coverage mutations, policy checks, and journal integration."""
import domain
import lexer


class OperationEngine:
    """Applies validated writes to a repository and its undo journal."""

    def __init__(self, repository, journal):
        self.repository = repository
        self.journal = journal

    def register(self, args):
        """Create a file record from id, path, total, and covered tokens."""
        if len(args) != 4:
            return ["ERR SYNTAX"]
        file_id, path, total_text, covered_text = args
        if not lexer.valid_identifier(file_id) or not lexer.valid_path(path):
            return ["ERR ARG"]
        total = lexer.parse_uint(total_text, 1, domain.MAX_TOTAL)
        covered = lexer.parse_uint(covered_text, 0, domain.MAX_TOTAL)
        if total is None or covered is None:
            return ["ERR RANGE"]
        if covered > total:
            return ["ERR RANGE"]
        if self.repository.get(file_id) is not None:
            return ["ERR EXISTS"]
        record = domain.build_record(file_id, path, total, covered)
        if record is None:
            return ["ERR RANGE"]
        self.repository.add(record)
        self.journal.record("REGISTER", file_id, None)
        return self.success_line("REGISTER", record)

    def update(self, args):
        """Replace measurements for an existing file."""
        if len(args) != 3:
            return ["ERR SYNTAX"]
        file_id, total_text, covered_text = args
        if not lexer.valid_identifier(file_id):
            return ["ERR ARG"]
        before = self.repository.get(file_id)
        if before is None:
            return ["ERR NOTFOUND"]
        total = lexer.parse_uint(total_text, 1, domain.MAX_TOTAL)
        covered = lexer.parse_uint(covered_text, 0, domain.MAX_TOTAL)
        if total is None or covered is None or covered > total:
            return ["ERR RANGE"]
        after = domain.replace_measurements(before, total, covered)
        if after is None:
            return ["ERR RANGE"]
        self.repository.update(after)
        self.journal.record("UPDATE", file_id, before)
        return self.success_line("UPDATE", after)

    def remove(self, args):
        """Delete an existing file and retain its previous state."""
        if len(args) != 1:
            return ["ERR SYNTAX"]
        file_id = args[0]
        if not lexer.valid_identifier(file_id):
            return ["ERR ARG"]
        before = self.repository.get(file_id)
        if before is None:
            return ["ERR NOTFOUND"]
        self.repository.remove(file_id)
        self.journal.record("REMOVE", file_id, before)
        return ["OK REMOVE " + file_id]

    def rollback(self, args):
        """Revert one or more successful mutations without journaling itself."""
        count = 1
        if len(args) > 1:
            return ["ERR SYNTAX"]
        if args:
            parsed = lexer.parse_uint(args[0], 1, 1000)
            if parsed is None:
                return ["ERR RANGE"]
            count = parsed
        if self.journal.depth() < count:
            return ["ERR EMPTY"]
        reverted = self.journal.undo(self.repository, count)
        return ["OK ROLLBACK %d %d" % (reverted, self.repository.count())]

    def success_line(self, command, record):
        """Render the acknowledgement and emit a critical-risk alert."""
        lines = ["OK %s %s %d %s" % (command, record.file_id, record.bps, record.heat)]
        if record.bps < domain.CRITICAL_BELOW:
            lines.append("ALERT %s" % record.file_id)
        return lines
