"""Stateful drift operations with policy checks and journal integration."""

from domain import make_rival, note_run, parse_run, parse_update
from journal import JournalLog
from lexer import CommandError, parse_int, require
from registry import Registry


class OperationEngine:
    """Coordinates validation, registry mutation, and rollback records."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _record(self, before, action):
        self.journal.record(before, action)

    def register(self, options):
        rival = make_rival(options)
        before = self.registry.snapshot()
        self.registry.add(rival)
        self._record(before, "REGISTER")
        return (
            "OK REGISTER id={0} car={1} power={2} control={3}"
            .format(rival["id"], rival["car"], rival["power"], rival["control"])
        )

    def run(self, options):
        args = parse_run(options)
        rival = self.registry.find(args["id"])
        before = self.registry.snapshot()
        score = note_run(rival, args["points"], args["combo"], args["clean"])
        self._record(before, "RUN")
        return (
            "OK RUN id={0} score={1} total={2} best={3} runs={4}"
            .format(rival["id"], score, rival["total"], rival["best"], rival["runs"])
        )

    def update(self, options):
        rival_id, field, value = parse_update(options)
        rival = self.registry.find(rival_id)
        before = self.registry.snapshot()
        rival[field] = value
        self._record(before, "UPDATE")
        return "OK UPDATE id={0} field={1} value={2}".format(rival_id, field, value)

    def remove(self, options):
        require(options, ("id",))
        rival_id = options["id"]
        self.registry.find(rival_id)
        before = self.registry.snapshot()
        self.registry.remove(rival_id)
        self._record(before, "REMOVE")
        return "OK REMOVE id={0}".format(rival_id)

    def rollback(self, options):
        require(options, ("n",))
        steps = parse_int(options["n"], 1, 100000)
        target = self.journal.rewind(steps)
        if target is None:
            raise CommandError("EMPTY")
        self.registry.restore(target)
        return "OK ROLLBACK steps={0} rivals={1}".format(steps, self.registry.size())
