"""Domain entities, bands and exact integer health-burden formulas."""

from dataclasses import dataclass, field

MAX_SYMPTOMS = 64
HIGH = "HIGH"
MODERATE = "MODERATE"
LOW = "LOW"


@dataclass
class SymptomLog:
    """One recorded symptom observation."""

    name: str
    severity: int
    minutes: int

    def clone(self):
        return SymptomLog(self.name, self.severity, self.minutes)


@dataclass
class Condition:
    """A tracked condition together with its symptom observations."""

    id: str
    name: str
    severity: int
    duration: int
    updates: int = 0
    symptoms: list = field(default_factory=list)

    def clone(self):
        return Condition(
            self.id,
            self.name,
            self.severity,
            self.duration,
            self.updates,
            [item.clone() for item in self.symptoms],
        )

    def symptom_count(self):
        return len(self.symptoms)

    def symptom_severity_sum(self):
        return sum(item.severity for item in self.symptoms)

    def symptom_minutes_sum(self):
        return sum(item.minutes for item in self.symptoms)

    def avg_symptom_x100(self):
        count = self.symptom_count()
        return 0 if count == 0 else self.symptom_severity_sum() * 100 // count

    def burden(self):
        """Scaled integer burden used for deterministic ranking."""
        return (
            self.severity * 100
            + self.duration * 2
            + self.symptom_count() * 25
            + self.symptom_severity_sum() * 10
            + self.symptom_minutes_sum() // 10
        )

    def band(self):
        return band_for(self.severity)


def band_for(severity):
    """Map a bounded severity to the public risk band."""
    if severity >= 7:
        return HIGH
    if severity >= 4:
        return MODERATE
    return LOW


def build_condition(identifier, name, severity, duration):
    """Construct a record only when domain invariants hold."""
    if not identifier or not name:
        return None
    if severity < 1 or severity > 10 or duration < 0 or duration > 3650:
        return None
    return Condition(identifier, name, severity, duration)


def add_symptom(condition, name, severity, minutes):
    """Append an observation, enforcing the per-condition storage bound."""
    if len(condition.symptoms) >= MAX_SYMPTOMS:
        return False
    condition.symptoms.append(SymptomLog(name, severity, minutes))
    return True
