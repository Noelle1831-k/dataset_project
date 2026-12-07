"""Stateful lab operations, policy enforcement and alert triggers."""
from domain import (
    MAX_TRIALS,
    TRIAL_HIGH,
    TRIAL_LOW,
    DomainError,
    build_session,
    check_trial,
)
from metrics import ALERT_THRESHOLD, alert_class, score_session


class OperationEngine:
    """Mutating command surface bound to one registry and one journal."""

    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def _commit(self, action, sid, mutate):
        """Snapshot, journal, then mutate so failures never dirty state."""
        state = self.registry.snapshot()
        self.journal.record(action, sid, state)
        mutate()

    def register(self, sid, domain, instrument, calibration):
        session = build_session(sid, domain, instrument, calibration)
        if self.registry.get(sid) is not None:
            raise DomainError("DUPLICATE", sid)
        self._commit("REGISTER", sid, lambda: self.registry.add(session))
        return ["OK REGISTER %s domain=%s instrument=%s" % (
            sid, domain, instrument)]

    def measure(self, sid, value):
        session = self.registry.get(sid)
        if session is None:
            raise DomainError("NOT_FOUND", sid)
        check_trial(value, len(session.trials))
        self._commit("MEASURE", sid, lambda: session.trials.append(value))
        lines = ["OK MEASURE %s n=%d median=%d" % (
            sid, len(session.trials), session.median())]
        if score_session(session) >= ALERT_THRESHOLD:
            lines.append("ALERT %s score=%d class=%s" % (
                sid, score_session(session), alert_class(session)))
        return lines

    def amend(self, sid, index, value):
        session = self.registry.get(sid)
        if session is None:
            raise DomainError("NOT_FOUND", sid)
        if index < 1 or index > len(session.trials):
            raise DomainError("RANGE", "trial-index")
        if value < TRIAL_LOW or value > TRIAL_HIGH:
            raise DomainError("RANGE", "trial")
        slot = index - 1

        def replace():
            session.trials[slot] = value

        self._commit("AMEND", sid, replace)
        lines = ["OK AMEND %s idx=%d value=%d median=%d" % (
            sid, index, value, session.median())]
        if score_session(session) >= ALERT_THRESHOLD:
            lines.append("ALERT %s score=%d class=%s" % (
                sid, score_session(session), alert_class(session)))
        return lines

    def discard(self, sid):
        session = self.registry.get(sid)
        if session is None:
            raise DomainError("NOT_FOUND", sid)
        self._commit("DISCARD", sid, lambda: self.registry.remove(sid))
        return ["OK DISCARD %s count=%d" % (sid, self.registry.session_count())]

    def rollback(self, steps):
        if steps < 1:
            raise DomainError("RANGE", "rollback")
        applied, restored = self.journal.rollback(steps)
        if applied == 0:
            raise DomainError("EMPTY", "journal")
        self.registry.restore(restored)
        return ["OK ROLLBACK applied=%d depth=%d" % (applied, self.journal.depth())]


def remaining_capacity(session):
    """Trials still accepted by a session, floor at zero."""
    left = MAX_TRIALS - len(session.trials)
    if left < 0:
        return 0
    return left
