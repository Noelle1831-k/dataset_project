"""Stateful mutation operations, policy rules and alert triggers."""

from domain import build_segment, render_segment
from journal import JournalLog
from lexer import dec_enum, dec_int, dec_name
from registry import Repository

UPDATABLE = (("flow", 0, 1000), ("accidents", 0, 100), ("quality", 0, 100))


class OperationEngine:
    """Owns the registry, its journal and the congestion alert buffer."""

    def __init__(self):
        self.repo = Repository()
        self.journal = JournalLog()
        self.alerts = []

    def _commit(self):
        self.repo.bump()
        self.journal.record(self.repo.snapshot())

    def register(self, pairs):
        sid = dec_name(pairs, "id")
        a = dec_name(pairs, "a", node=True)
        b = dec_name(pairs, "b", node=True)
        cls = dec_enum(pairs, "class", ("HWY", "ART", "LOC"))
        length = dec_int(pairs, "length", 1, 100000)
        quality = dec_int(pairs, "quality", 0, 100, default=100)
        if self.repo.has(sid):
            raise ValueError("ERR DUP")
        seg = build_segment(sid, a, b, cls, length, quality)
        self.repo.put(seg)
        self._commit()
        return "OK REGISTER id=%s count=%d" % (seg.sid, self.repo.count())

    def update(self, pairs):
        sid = dec_name(pairs, "id")
        seg = self.repo.get(sid)
        if seg is None:
            raise ValueError("ERR NOTFOUND")
        changes = {}
        for key, low, high in UPDATABLE:
            if key in pairs:
                changes[key] = dec_int(pairs, key, low, high)
        if not changes:
            raise ValueError("ERR ARG")
        for key in changes:
            setattr(seg, key, changes[key])
        self._commit()
        if seg.is_congested() and seg.sid not in self.alerts:
            self.alerts.append(seg.sid)
        return ("OK UPDATE id=%s flow=%d accidents=%d quality=%d rev=%d"
                % (seg.sid, seg.flow, seg.accidents, seg.quality, self.repo.rev))

    def remove(self, pairs):
        sid = dec_name(pairs, "id")
        if not self.repo.has(sid):
            raise ValueError("ERR NOTFOUND")
        self.repo.drop(sid)
        self._commit()
        if sid in self.alerts:
            self.alerts.remove(sid)
        return "OK REMOVE id=%s count=%d rev=%d" % (sid, self.repo.count(), self.repo.rev)

    def inspect(self, pairs):
        sid = dec_name(pairs, "id")
        seg = self.repo.get(sid)
        if seg is None:
            raise ValueError("ERR NOTFOUND")
        return render_segment(seg)

    def rollback(self, pairs):
        steps = dec_int(pairs, "steps", 1, 50, default=1)
        if not self.journal.can_rewind(steps):
            raise ValueError("ERR EMPTY")
        snap = self.journal.rewind(steps)
        self.repo.restore(snap)
        return ("OK ROLLBACK steps=%d depth=%d count=%d rev=%d"
                % (steps, self.journal.depth(), self.repo.count(), self.repo.rev))
