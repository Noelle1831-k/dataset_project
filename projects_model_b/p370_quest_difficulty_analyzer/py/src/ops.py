"""Stateful command operations, policy triggers, and mutation journaling."""

from domain import STAT_FIELDS, DomainError, build_quest
from journal import JournalLog
from registry import Registry
from search import apply_filter, leaderboard

class OperationEngine:
    """Coordinates registry mutations, history, and query rendering."""

    def __init__(self):
        self.registry = Registry()
        self.journal = JournalLog()

    def _only(self, fields, allowed, required=()):
        missing = [key for key in required if key not in fields]
        if missing:
            raise DomainError("BAD_ARG", "missing " + missing[0])
        unknown = [key for key in fields if key not in allowed]
        if unknown:
            raise DomainError("BAD_ARG", "unknown " + unknown[0])

    def register(self, fields):
        self._only(fields, ("id",) + STAT_FIELDS, ("id",) + STAT_FIELDS)
        quest = build_quest(fields)
        self.registry.add(quest)
        self.journal.record("register", None, quest.snapshot())
        return [f"OK REGISTERED id={quest.qid} score={quest.score()} "
                f"band={quest.band()} alert={quest.alert()}"]

    def update(self, fields):
        self._only(fields, ("id",) + STAT_FIELDS, ("id",))
        qid = fields["id"]
        changes = {key: fields[key] for key in STAT_FIELDS if key in fields}
        if not changes:
            raise DomainError("BAD_ARG", "no update fields")
        before = self.registry.get(qid)
        quest = build_quest(before.snapshot(), changes)
        self.registry.replace(quest)
        self.journal.record("update", before.snapshot(), quest.snapshot())
        return [f"OK UPDATED id={quest.qid} score={quest.score()} "
                f"band={quest.band()} alert={quest.alert()}"]

    def remove(self, fields):
        self._only(fields, ("id",), ("id",))
        before = self.registry.get(fields["id"])
        self.registry.remove(fields["id"])
        self.journal.record("remove", before.snapshot(), None)
        return [f"OK REMOVED id={before.qid}"]

    def apply_filter(self, fields):
        self._only(fields, ("id", "tier", "min", "max", "sort", "order", "top"))
        quests = apply_filter(self.registry.all(), fields)
        from metrics import render_quests
        return render_quests(quests, "FILTER")

    def leaderboard(self, fields):
        self._only(fields, ("k",), ("k",))
        if not fields["k"].isdigit():
            raise DomainError("BAD_ARG", "k must be an integer")
        k = int(fields["k"])
        if k < 1 or k > 100:
            raise DomainError("RANGE", "k outside 1..100")
        rows = leaderboard(self.registry.all(), k)
        from metrics import render_leaderboard
        return render_leaderboard(rows)

    def rollback(self, fields):
        self._only(fields, ("n",), ("n",))
        if not fields["n"].isdigit():
            raise DomainError("BAD_ARG", "n must be an integer")
        n = int(fields["n"])
        if n < 1 or n > 50:
            raise DomainError("RANGE", "n outside 1..50")
        reverted = self.journal.rollback(self.registry, n)
        return [f"OK ROLLBACK reverted={reverted} remaining={len(self.journal.transactions)}"]
