"""Collection rollups, condition distribution, and leaderboard formatting."""
from __future__ import annotations

from domain import CONDITIONS
from registry import Repository


def report_lines(repository: Repository, tick: int) -> list[str]:
    """Build the complete deterministic REPORT response."""
    cards, units, value, score = repository.totals()
    average = score // cards if cards > 0 else 0
    lines = [
        f"REPORT cards={cards} units={units} value={value} "
        f"score={score} avg={average} tick={tick}"
    ]
    counts = repository.condition_counts()
    bucket = " ".join(f"{name}={counts.get(name, 0)}" for name in CONDITIONS)
    lines.append(f"CONDS {bucket}")
    ranked = repository.all_cards()
    ranked.sort(key=lambda card: card.card_id)
    ranked.sort(key=lambda card: card.score(), reverse=True)
    top = ranked[:3]
    lines.append(f"LEADER count={len(top)}")
    for index, card in enumerate(top, start=1):
        lines.append(f"LEADER {index} id={card.card_id} score={card.score()}")
    return lines
