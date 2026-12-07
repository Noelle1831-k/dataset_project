"""Predicate filtering, range scanning and stable rankings."""
from typing import List, Optional

from domain import Threat

def matches(threat: Threat, status: str = "ANY", min_severity: int = 1,
            min_confidence: int = 0, source: Optional[str] = None) -> bool:
    """Evaluate the conjunctive filter predicate for one record."""
    if status != "ANY" and threat.status != status:
        return False
    if threat.severity < min_severity:
        return False
    if threat.confidence < min_confidence:
        return False
    if source is not None and threat.source != source:
        return False
    return True

def filter_records(records: List[Threat], status: str, min_severity: int,
                   min_confidence: int, source: Optional[str],
                   limit: int) -> List[Threat]:
    """Return filtered records sorted by risk descending, identifier ascending."""
    hits = [item for item in records
            if matches(item, status, min_severity, min_confidence, source)]
    hits.sort(key=lambda item: (-item.risk(), item.id))
    return hits[:limit]

def top_open(records: List[Threat], count: int) -> List[Threat]:
    """Rank only OPEN threats, using the canonical tie-break order."""
    active = [item for item in records if item.status == "OPEN"]
    active.sort(key=lambda item: (-item.risk(), item.id))
    return active[:count]
