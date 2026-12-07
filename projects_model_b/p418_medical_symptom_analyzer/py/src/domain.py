"""Condition entity, bounds and the derived risk scale."""

ACUITY_MIN = 0
ACUITY_MAX = 100
WEIGHT_MIN = 1
WEIGHT_MAX = 1000
MAX_RECORDS = 256
JOURNAL_CAP = 64

BAND_CRITICAL = "CRITICAL"
BAND_HIGH = "HIGH"
BAND_MODERATE = "MODERATE"
BAND_LOW = "LOW"


class Condition:
    """A registered condition with its symptom profile."""

    __slots__ = ("cid", "name", "acuity", "weight", "symptoms")

    def __init__(self, cid, name, acuity, weight, symptoms):
        self.cid = cid
        self.name = name
        self.acuity = acuity
        self.weight = weight
        self.symptoms = tuple(symptoms)

    def symptom_count(self):
        return len(self.symptoms)

    def has_symptom(self, symptom):
        return symptom in self.symptoms

    def copy(self):
        return Condition(self.cid, self.name, self.acuity, self.weight, self.symptoms)


def risk_index(acuity, weight):
    """Scaled 0..10000 risk score, exact integer floor division."""
    return (acuity * weight) // 10


def risk_band(risk):
    if risk >= 7000:
        return BAND_CRITICAL
    if risk >= 4500:
        return BAND_HIGH
    if risk >= 2000:
        return BAND_MODERATE
    return BAND_LOW


def build_condition(cid, name, acuity, weight, symptoms):
    """Build an entity and assert its invariants."""
    if not symptoms or len(symptoms) > 8:
        raise ValueError("symptom profile")
    if acuity < ACUITY_MIN or acuity > ACUITY_MAX:
        raise ValueError("acuity")
    if weight < WEIGHT_MIN or weight > WEIGHT_MAX:
        raise ValueError("weight")
    unique = tuple(sorted(set(symptoms)))
    return Condition(cid, name, acuity, weight, unique)


def condition_risk(cond):
    return risk_index(cond.acuity, cond.weight)


def condition_band(cond):
    return risk_band(condition_risk(cond))
