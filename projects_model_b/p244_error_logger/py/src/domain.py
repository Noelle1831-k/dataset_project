"""Error-record entity, enumerations, and exact integer risk score."""
from dataclasses import dataclass
from typing import Dict

SEVERITIES = ("LOW", "MEDIUM", "HIGH", "CRITICAL")
STATUSES = ("OPEN", "RESOLVED")
SEV_POINTS = {"LOW": 1000, "MEDIUM": 2500, "HIGH": 4500, "CRITICAL": 7000}
SCORE_CAP = 10000


def valid_severity(value: str) -> bool:
    """Return whether the normalized severity is known."""
    return value in SEV_POINTS


def valid_status(value: str) -> bool:
    """Return whether the normalized lifecycle state is known."""
    return value in STATUSES


def safe_score(value: int) -> int:
    """Clamp a computed score into the published range."""
    if value < 0:
        return 0
    return value if value <= SCORE_CAP else SCORE_CAP


def risk_band(score: int) -> str:
    """Classify a score for compact diagnostics."""
    if score >= 7000:
        return "SEVERE"
    if score >= 4500:
        return "ELEVATED"
    return "NORMAL"


@dataclass
class ErrorRecord:
    """One mutable error entry held by the repository."""
    error_id: str
    project: str
    module: str
    severity: str
    status: str
    occurrences: int
    message: str
    created_tick: int
    updated_tick: int

    def score(self, tick: int) -> int:
        """Compute the deterministic risk score at the supplied tick."""
        age = tick - self.created_tick
        if age < 0:
            age = 0
        occurrence_points = min(self.occurrences, 50) * 50
        age_points = min(age, 100) * 10
        return safe_score(SEV_POINTS[self.severity] + occurrence_points + age_points)

    def to_dict(self) -> Dict[str, object]:
        """Serialize every field for journal snapshots."""
        return {
            "id": self.error_id, "project": self.project, "module": self.module,
            "severity": self.severity, "status": self.status,
            "occurrences": self.occurrences, "msg": self.message,
            "created": self.created_tick, "updated": self.updated_tick,
        }

    @classmethod
    def from_dict(cls, data: Dict[str, object]) -> "ErrorRecord":
        """Rebuild a record from a journal snapshot."""
        return cls(
            str(data["id"]), str(data["project"]), str(data["module"]),
            str(data["severity"]), str(data["status"]), int(data["occurrences"]),
            str(data["msg"]), int(data["created"]), int(data["updated"]),
        )


def make_record(error_id: str, project: str, module: str, severity: str,
                occurrences: int, message: str, tick: int) -> ErrorRecord:
    """Build a new OPEN record stamped with the current tick."""
    return ErrorRecord(error_id, project, module, severity, "OPEN", occurrences,
                       message, tick, tick)
