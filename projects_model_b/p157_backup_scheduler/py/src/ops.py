"""Stateful domain operations, policy rules and threshold triggers."""

from domain import bump_failure, check_freq, new_job, settle_success
from lexer import LexError, parse_id, parse_int


class OperationEngine:
    """Mutating command surface bound to one registry and one journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _require(self, job_id):
        """Resolve an existing job or raise NOT_FOUND."""
        if not self.registry.has(job_id):
            raise LexError("NOT_FOUND")
        return self.registry.get(job_id)

    def _commit(self, op, mutate):
        """Snapshot first, then apply, then render the ack line."""
        self.journal.record(op, self.registry.snapshot())
        return mutate()

    def register(self, pairs):
        if self.registry.has(pairs["id"]):
            raise LexError("DUP_ID")
        job = new_job(
            parse_id(pairs["id"]),
            pairs["src"],
            pairs["dest"],
            pairs["freq"],
            parse_int(pairs["size"], 0, 1000000, "BAD_SIZE"),
            parse_int(pairs["priority"], 0, 100, "BAD_PRIORITY"),
        )
        self._commit("REGISTER", lambda: self.registry.add(job))
        return ["OK REGISTERED id=%s total=%d" % (job["id"], self.registry.size())]

    def update(self, pairs):
        job = self._require(pairs["id"])
        field = pairs["field"]
        raw = pairs["value"]
        if field == "priority":
            value = parse_int(raw, 0, 100, "BAD_PRIORITY")
        elif field == "size":
            value = parse_int(raw, 0, 1000000, "BAD_SIZE")
        elif field == "freq":
            value = check_freq(raw)
        elif field == "dest":
            value = raw
        else:
            raise LexError("BAD_FIELD")
        self._commit("UPDATE", lambda: job.__setitem__(field, value))
        return ["OK UPDATED id=%s field=%s value=%s" % (job["id"], field, value)]

    def remove(self, pairs):
        job = self._require(pairs["id"])
        self._commit("REMOVE", lambda: self.registry.remove(job["id"]))
        return ["OK REMOVED id=%s total=%d" % (job["id"], self.registry.size())]

    def run(self, pairs):
        job = self._require(pairs["id"])
        result = pairs["result"]
        if result not in ("ok", "fail"):
            raise LexError("BAD_RESULT")
        amount = parse_int(pairs["bytes"], 0, 1000000000, "BAD_BYTES")

        def apply_run():
            job["runs"] += 1
            job["last"] = result
            if result == "ok":
                job["bytes"] += amount
                settle_success(job)
            else:
                bump_failure(job)

        self._commit("RUN", apply_run)
        return [
            "OK RAN id=%s result=%s status=%s runs=%d failures=%d bytes=%d"
            % (job["id"], result, job["status"], job["runs"], job["failures"], job["bytes"])
        ]

    def rollback(self, pairs):
        steps = parse_int(pairs["steps"], 1, 100, "BAD_STEPS")
        if self.journal.depth() == 0:
            raise LexError("NO_HISTORY")
        if steps > self.journal.depth():
            raise LexError("BAD_STEPS")
        rows = self.journal.replay(steps)
        self.registry.restore(rows)
        return ["OK ROLLBACK steps=%d restored=%d" % (steps, self.registry.size())]
