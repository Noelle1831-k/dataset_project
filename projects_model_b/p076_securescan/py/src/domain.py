"""Domain entities, security constants, and derived threat measurements."""
from dataclasses import dataclass

CATEGORY_WEIGHTS = {
    "malware": 4,
    "ransomware": 5,
    "pup": 2,
    "integrity": 3,
    "suspicious": 2,
}
CATEGORIES = tuple(CATEGORY_WEIGHTS)
STATUSES = ("OPEN", "QUARANTINED", "IGNORED", "CLEARED")
AUTO_QUARANTINE = ("malware", "ransomware")


@dataclass
class Entity:
    scan_id: str
    target: str
    risk: int
    category: str
    size_kb: int
    status: str = "OPEN"


def category_weight(category):
    """Return the fixed integer weight for a scan category."""
    return CATEGORY_WEIGHTS.get(category, 0)


def threat_index(risk, category):
    """Integer threat index in 0..2000; exact floor division."""
    return (risk * category_weight(category) * 2) // 5


def severity(risk):
    """Classify risk into the fixed five-band severity ladder."""
    if risk >= 800:
        return "CRITICAL"
    if risk >= 600:
        return "HIGH"
    if risk >= 400:
        return "MEDIUM"
    if risk >= 100:
        return "LOW"
    return "CLEAN"


def auto_quarantine(entity):
    """Automatic quarantine policy flag for malware-like findings."""
    return entity.category in AUTO_QUARANTINE and entity.risk >= 600


def valid_category(category):
    return category in CATEGORY_WEIGHTS


def valid_status(status):
    return status in STATUSES


def clone(entity):
    """Copy an entity so journal snapshots stay immutable."""
    return Entity(entity.scan_id, entity.target, entity.risk,
                  entity.category, entity.size_kb, entity.status)


def new_entity(scan_id, target, risk, category, size_kb):
    return Entity(scan_id, target, risk, category, size_kb, "OPEN")
