"""Deterministic multi-key ordering, top-K selection and remediation priority."""
from typing import List, Tuple

from analytics import calc_score, grade_of
from store import Item


def rank_items(items: List[Item], limit: int) -> List[Item]:
    ordered = sorted(items, key=lambda entry: (-calc_score(entry), entry.cx, entry.ident))
    if len(ordered) > limit:
        return ordered[:limit]
    return ordered


def rank_line(position: int, item: Item) -> str:
    score = calc_score(item)
    return "#%d %s score=%d grade=%s" % (position, item.ident, score, grade_of(score))


def _trial_gain(item: Item, field: str, value: int) -> int:
    base = calc_score(item)
    trial = item.copy()
    trial.set_field(field, value)
    return calc_score(trial) - base


def recommendation_candidates(item: Item) -> List[Tuple[int, str]]:
    candidates = []
    candidates.append((_trial_gain(item, "cx", item.cx // 2), "SPLIT_MODULE"))
    candidates.append((_trial_gain(item, "dup", item.dup - item.dup // 4), "DEDUPE"))
    raised = item.cov + 1000
    if raised > 10000:
        raised = 10000
    candidates.append((_trial_gain(item, "cov", raised), "ADD_TESTS"))
    candidates.append((_trial_gain(item, "style", 0), "FIX_STYLE"))
    return candidates


def recommendations(item: Item) -> List[Tuple[str, int]]:
    actionable = []
    for gain, action in recommendation_candidates(item):
        if gain > 0:
            actionable.append((action, gain))
    if not actionable:
        return [("MAINTAIN", 0)]
    actionable.sort(key=lambda pair: (-pair[1], pair[0]))
    return actionable
