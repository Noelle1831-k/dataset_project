"""Read-side projections: record formatting, score filtering and range scans."""
from typing import List

from analytics import calc_score, flags_text, grade_of, metric_value
from parser import NUMERIC_FIELDS
from store import Item


def format_mod(item: Item) -> str:
    score = calc_score(item)
    return (
        "MOD %s %s loc=%d cx=%d dup=%d cov=%d style=%d score=%d grade=%s flags=%s"
        % (item.ident, item.name, item.loc, item.cx, item.dup, item.cov,
           item.style, score, grade_of(score), flags_text(item))
    )


def filter_by_score(items: List[Item], min_score: int) -> List[Item]:
    if min_score <= 0:
        return list(items)
    return [item for item in items if calc_score(item) >= min_score]


def scan_range(items: List[Item], field: str, low: int, high: int) -> List[Item]:
    if field not in NUMERIC_FIELDS:
        return []
    selected = []
    for item in items:
        value = metric_value(item, field)
        if value >= low and value <= high:
            selected.append(item)
    selected.sort(key=lambda entry: entry.ident)
    return selected
