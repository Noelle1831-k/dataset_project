"""Domain entities, bounds and invariants for symptom entries."""

from dataclasses import dataclass

SEV_MIN = 1
SEV_MAX = 10
DUR_MAX = 1440
HIGH_SEV = 8
MAX_ENTRIES = 4096
MAX_HISTORY = 1000
MAX_RANK = 50
DEFAULT_RANK = 5

ST_OK = 0
ST_BAD_ARG = 1
ST_NOT_FOUND = 2
ST_EMPTY = 3


@dataclass
class Entry:
    """One logged symptom observation."""

    sid: str
    patient: str
    symptom: str
    severity: int
    duration: int
    rev: int = 1

    def render(self):
        """Canonical ITEM row used by FILTER."""
        return "ITEM %s %s %s %d %d %d" % (
            self.sid, self.patient, self.symptom,
            self.severity, self.duration, self.rev,
        )

    def snapshot(self):
        """Plain dict copy preserved by the journal."""
        return {
            "sid": self.sid,
            "patient": self.patient,
            "symptom": self.symptom,
            "severity": self.severity,
            "duration": self.duration,
            "rev": self.rev,
        }


def make_entry(sid, patient, symptom, severity, duration):
    """Build an entry after checking invariant ranges."""
    if severity < SEV_MIN or severity > SEV_MAX:
        raise ValueError("severity")
    if duration < 0 or duration > DUR_MAX:
        raise ValueError("duration")
    return Entry(sid, patient, symptom, severity, duration, 1)


def restore_entry(data):
    """Rebuild an entry from a journal snapshot."""
    return Entry(
        data["sid"], data["patient"], data["symptom"],
        data["severity"], data["duration"], data["rev"],
    )


def is_high_severity(severity):
    """Trigger predicate for the alert channel."""
    return severity >= HIGH_SEV


def status_name(code):
    """Map internal status codes back to wire error tokens."""
    if code == ST_BAD_ARG:
        return "BAD_ARG"
    if code == ST_NOT_FOUND:
        return "NOT_FOUND"
    if code == ST_EMPTY:
        return "EMPTY"
    return "OK"
