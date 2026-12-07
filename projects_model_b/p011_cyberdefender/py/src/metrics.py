"""Integer statistical rollups and canonical output formatting."""
from typing import Dict, List

from domain import Threat

def compute_report(records: List[Threat]) -> Dict[str, int]:
    """Compute count, status totals, critical total and risk statistics."""
    total = len(records)
    if total == 0:
        return {"total": 0, "open": 0, "mitigated": 0, "ignored": 0,
                "critical": 0, "mean": 0, "median": 0, "max": 0}
    risks: List[int] = []
    open_count = 0
    mitigated = 0
    ignored = 0
    critical = 0
    total_risk = 0
    for item in records:
        risk = item.risk()
        risks.append(risk)
        total_risk += risk
        if item.status == "OPEN":
            open_count += 1
        elif item.status == "MITIGATED":
            mitigated += 1
        else:
            ignored += 1
        if (item.status == "OPEN" and item.severity >= 4
                and item.confidence >= 8500):
            critical += 1
    risks.sort()
    middle = total // 2
    if total % 2 == 1:
        median = risks[middle]
    else:
        median = (risks[middle - 1] + risks[middle]) // 2
    return {"total": total, "open": open_count, "mitigated": mitigated,
            "ignored": ignored, "critical": critical,
            "mean": total_risk // total, "median": median, "max": risks[-1]}

def format_record(threat: Threat) -> str:
    """Render one record with its derived risk score."""
    return ("id=%s severity=%d confidence=%d status=%s source=%s risk=%d revision=%d"
            % (threat.id, threat.severity, threat.confidence, threat.status,
               threat.source, threat.risk(), threat.revision))

def format_rank(rank: int, threat: Threat) -> str:
    """Render one leaderboard row."""
    return ("RANK %d id=%s risk=%d severity=%d confidence=%d"
            % (rank, threat.id, threat.risk(), threat.severity, threat.confidence))

def format_report(stats: Dict[str, int]) -> str:
    """Render the aggregate report line."""
    return ("OK REPORT total=%d open=%d mitigated=%d ignored=%d critical=%d "
            "mean_risk=%d median_risk=%d max_risk=%d"
            % (stats["total"], stats["open"], stats["mitigated"], stats["ignored"],
               stats["critical"], stats["mean"], stats["median"], stats["max"]))
