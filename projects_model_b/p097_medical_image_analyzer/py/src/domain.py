"""Domain entities, constants, and severity invariants."""

from dataclasses import dataclass, field

MODALITIES = ("CT", "MR", "XR", "US")
REGIONS = ("HEAD", "CHEST", "ABDOMEN", "PELVIS", "SPINE")
LESION_TYPES = ("NODULE", "MASS", "CALC", "FRACTURE", "OPACITY")
STATUS_REGISTERED = "REGISTERED"
STATUS_ANALYZED = "ANALYZED"
MAX_LESIONS = 24


@dataclass
class Lesion:
    kind: str
    size: int
    confidence: int


@dataclass
class Study:
    ident: str
    modality: str
    region: str
    quality: int
    lesions: list = field(default_factory=list)
    analyzed: bool = False


def make_study(ident, modality, region, quality):
    """Build a validated study entity."""
    return Study(ident, modality, region, quality)


def lesion_points(lesion):
    """Exact integer risk points for one lesion."""
    capped = min(lesion.size, 100)
    return (lesion.confidence * (100 + capped)) // 1000


def study_score(study):
    """Aggregate capped severity for a study."""
    total = 0
    for lesion in study.lesions:
        total += lesion_points(lesion)
    return min(total, 9999)


def grade_for(score):
    """Map an integer score to a clinical grade."""
    if score == 0:
        return "NORMAL"
    if score <= 250:
        return "LOW"
    if score <= 750:
        return "MODERATE"
    if score <= 1500:
        return "HIGH"
    return "CRITICAL"


def alerts_for(study):
    """Derive deterministic alert tokens in fixed order."""
    score = study_score(study)
    alerts = []
    if any(x.confidence >= 9000 and x.size >= 20 for x in study.lesions):
        alerts.append("PRIORITY")
    if score >= 1500:
        alerts.append("HIGH_BURDEN")
    if grade_for(score) == "CRITICAL":
        alerts.append("CRITICAL")
    if study.quality < 50:
        alerts.append("LOW_QUALITY")
    return "|".join(alerts) if alerts else "NONE"


def status_of(study):
    """Return the report-readiness status token."""
    return STATUS_ANALYZED if study.analyzed else STATUS_REGISTERED
