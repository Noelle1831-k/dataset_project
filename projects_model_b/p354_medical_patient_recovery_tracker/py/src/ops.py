"""Stateful mutation engine: registration, milestones, status and rollback."""

import domain
import metrics


class OperationEngine:
    """Coordinates the registry with the journal so every change is reversible."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, pid, name, plan, baseline):
        if self.registry.exists(pid):
            raise domain.DomainError("DUP_ID")
        patient = domain.build_patient(pid, name, plan, baseline)
        self.journal.record(pid, "REGISTER", None, -1)
        self.registry.insert(patient)
        return "OK REGISTERED id=%s score=%d status=%s" % (
            patient.pid, patient.score(), patient.status,
        )

    def milestone(self, pid, kind, points):
        patient = self._require(pid)
        snapshot = patient.clone()
        slot = self.registry.index_of(pid)
        item = domain.add_milestone(patient, kind, points)
        self.journal.record(pid, "MILESTONE", snapshot, slot)
        return "OK MILESTONE id=%s seq=%d score=%d adherence_bps=%d" % (
            patient.pid, item.seq, patient.score(), patient.adherence_bps(),
        )

    def update(self, pid, status):
        patient = self._require(pid)
        snapshot = patient.clone()
        slot = self.registry.index_of(pid)
        old = patient.status
        domain.change_status(patient, status)
        self.journal.record(pid, "UPDATE", snapshot, slot)
        self.registry.mark_status(old, patient.status)
        return "OK UPDATED id=%s status=%s" % (patient.pid, patient.status)

    def report(self, pid):
        patient = self._require(pid)
        return metrics.report_line(patient)

    def rollback(self, pid, steps):
        if pid is not None and not self.registry.exists(pid):
            raise domain.DomainError("NOT_FOUND")
        if self.journal.is_empty() or steps <= 0:
            raise domain.DomainError("EMPTY")
        events = self.journal.last_for(pid, steps) if pid else self.journal.last_global(steps)
        if not events:
            raise domain.DomainError("EMPTY")
        self._replay(events)
        removed = self.journal.drop(events)
        self.registry.retally()
        if pid is not None:
            restored = self.registry.get(pid)
            score = restored.score() if restored is not None else 0
            return "OK ROLLBACK id=%s reverted=%d score=%d" % (pid, removed, score)
        return "OK ROLLBACK scope=global reverted=%d patients=%d" % (
            removed, self.registry.size(),
        )

    def _replay(self, events):
        for event in reversed(events):
            if event.prev is None:
                self.registry.remove(event.pid)
            else:
                self.registry.restore(event.prev)

    def _require(self, pid):
        patient = self.registry.get(pid)
        if patient is None:
            raise domain.DomainError("NOT_FOUND")
        return patient

    def journal_summary(self):
        return "JOURNAL live=%d archived=%d patients=%d" % (
            self.journal.size(), self.journal.archived_count(), self.registry.size(),
        )
