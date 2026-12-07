"""OPS: stateful command operations and mutation policy."""
from domain import build_record
import metrics
import search


class OperationEngine:
    """Dispatch decoded commands against registry and journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def execute(self, request):
        cmd, args = request["cmd"], request["args"]
        if cmd == "REGISTER":
            record = build_record(args[0], args[1], args[2], args[3])
            if self.registry.contains(record.id):
                raise ValueError("EXISTS")
            self.registry.add(record)
            self.journal.push("REGISTER", record.id, None)
            return ["OK REGISTER id={}".format(record.id)]
        if cmd == "UPDATE":
            old = self.registry.get(args[0])
            record = build_record(old.id, old.path, args[1], args[2])
            self.registry.put(record)
            self.journal.push("UPDATE", record.id, old)
            return ["OK UPDATE id={}".format(record.id)]
        if cmd == "REMOVE":
            old = self.registry.get(args[0])
            self.registry.discard(old.id)
            self.journal.push("REMOVE", old.id, old)
            return ["OK REMOVE id={}".format(old.id)]
        if cmd == "FILTER":
            rows = search.filter_records(self.registry.records(), args[0],
                                         args[1], args[2])
            return metrics.render_filter(rows)
        if cmd == "LEADERBOARD":
            rows = search.leaderboard(self.registry.records(), args[0])
            return metrics.render_leaderboard(rows)
        if cmd == "REPORT":
            return [metrics.report_line(self.registry.records())]
        if cmd == "ROLLBACK":
            actual = self.journal.rollback(self.registry, args[0])
            return ["ROLLBACK count={}".format(actual)]
        raise ValueError("SYNTAX")
