"""Stateful register, scan, quarantine and rollback operations."""
import domain
from lexer import parse_int, valid_id, valid_zone

ERR_ARG = "ERR ARG"
ERR_EXISTS = "ERR EXISTS"
ERR_NOT_FOUND = "ERR NOT_FOUND"
ERR_STATE = "ERR STATE"
ERR_POLICY = "ERR POLICY"
ERR_EMPTY = "ERR EMPTY"


class OperationEngine:
    """Applies validated mutations atomically and records undo snapshots."""

    def __init__(self, repo, journal):
        self.repo = repo
        self.journal = journal

    def register(self, args):
        """Create an artifact after full argument and uniqueness checks."""
        if len(args) != 3:
            return ERR_ARG
        ident, zone, raw_risk = args
        if not valid_id(ident) or not valid_zone(zone):
            return ERR_ARG
        risk = parse_int(raw_risk, 0, domain.MAX_RISK)
        if risk is None:
            return ERR_ARG
        if self.repo.get(ident) is not None:
            return ERR_EXISTS
        self.repo.add(domain.make_threat(ident, zone, risk))
        self.journal.push("REGISTER", ident, None)
        return f"OK REGISTER {ident} zone={zone} risk={risk}"

    def scan(self, args):
        """Apply bounded exposure, threat accrual and automatic isolation."""
        if len(args) != 2 or not valid_id(args[0]):
            return ERR_ARG
        ident = args[0]
        item = self.repo.get(ident)
        if item is None:
            return ERR_NOT_FOUND
        delta = parse_int(args[1], 1, 5000)
        if delta is None:
            return ERR_ARG
        before = item.clone()
        item.risk = min(domain.MAX_RISK, item.risk + delta)
        item.threats += delta // 500
        item.scans += 1
        if domain.should_quarantine(item.risk):
            item.quarantined = True
        self.journal.push("SCAN", ident, before)
        alert = 1 if domain.is_alert(item.risk) else 0
        return (f"OK SCAN {ident} risk={item.risk} threats={item.threats} "
                f"scans={item.scans} status={item.status} alert={alert}")

    def quarantine(self, args):
        """Toggle isolation with an explicit release-risk policy."""
        if len(args) != 2 or not valid_id(args[0]):
            return ERR_ARG
        ident = args[0]
        mode = args[1].upper()
        if mode not in ("ON", "OFF"):
            return ERR_ARG
        item = self.repo.get(ident)
        if item is None:
            return ERR_NOT_FOUND
        if (mode == "ON" and item.quarantined) or (mode == "OFF" and not item.quarantined):
            return ERR_STATE
        if mode == "OFF" and item.risk > domain.RELEASE_LIMIT:
            return ERR_POLICY
        before = item.clone()
        item.quarantined = mode == "ON"
        self.journal.push("QUARANTINE", ident, before)
        state = "ON" if item.quarantined else "OFF"
        return f"OK QUARANTINE {ident} state={state} risk={item.risk}"

    def rollback(self, args):
        """Restore recent mutation snapshots; rollback itself is not logged."""
        if len(args) != 1:
            return ERR_ARG
        count = parse_int(args[0], 1, 50)
        if count is None:
            return ERR_ARG
        if self.journal.depth() == 0:
            return ERR_EMPTY
        applied = self.journal.rollback(self.repo, count)
        return f"OK ROLLBACK applied={applied} remaining={self.journal.depth()}"
