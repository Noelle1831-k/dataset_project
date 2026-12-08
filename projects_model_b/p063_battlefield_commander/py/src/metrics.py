"""Statistical rollups and canonical output formatting."""

from typing import Any, Dict, List

from domain import Squad
from search import rank_squads


def median_value(values: List[int]) -> int:
    """Return a lower-median integer for an ordered numeric sample."""
    count = len(values)
    if count == 0:
        return 0
    ordered = sorted(values)
    if count % 2 == 1:
        return ordered[count // 2]
    return (ordered[count // 2 - 1] + ordered[count // 2]) // 2


def build_summary(state: Any, squads: List[Squad]) -> Dict[str, Any]:
    """Aggregate roster and battle statistics without floating point."""
    count = len(squads)
    strengths = [s.strength for s in squads]
    scores = [s.score() for s in squads]
    total = sum(strengths)
    top = rank_squads(squads, "score")[0] if count > 0 else None
    return {"squads": count, "sectors": len({s.sector for s in squads}),
            "total_strength": total, "mean_strength": total // count if count else 0,
            "median_strength": median_value(strengths),
            "min_strength": min(strengths) if count else 0,
            "max_strength": max(strengths) if count else 0,
            "avg_score": sum(scores) // count if count else 0,
            "top_id": top.sid if top is not None else "-",
            "top_score": top.score() if top is not None else 0,
            "battles": state.battles, "wins": state.wins, "losses": state.losses}


def format_squad(squad: Squad) -> str:
    """Render one filtered roster row."""
    return (f"SQUAD id={squad.sid} type={squad.unit} strength={squad.strength} "
            f"sector={squad.sector} stance={squad.stance} score={squad.score()}")


def format_report(summary: Dict[str, Any]) -> str:
    """Render the aggregate REPORT line in a fixed field order."""
    fields = ("squads", "sectors", "total_strength", "mean_strength", "median_strength",
              "min_strength", "max_strength", "avg_score", "top_id", "top_score",
              "battles", "wins", "losses")
    body = " ".join(f"{key}={summary[key]}" for key in fields)
    return f"OK REPORT {body}"
