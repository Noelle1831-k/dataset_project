"""Catalog filtering, multi-key ordering and top-K leaderboards."""

from domain import SORT_KEYS
from lexer import parse_int, read_id, require_keys
import metrics


def handle_filter(registry, args):
    """FILTER exercises and emit stable canonical rows."""
    bad = require_keys(args, ("condition", "max_level", "max_impact", "sort",
                              "limit"), ("condition",))
    if bad:
        return [bad]
    condition, err1 = read_id(args, "condition")
    max_level, err2 = parse_int(args, "max_level", False, 5, 1, 5)
    max_impact, err3 = parse_int(args, "max_impact", False, 100, 0, 100)
    limit, err4 = parse_int(args, "limit", False, 100, 1, 100)
    sort_key, err5 = read_id(args, "sort", False)
    if err1 or err2 or err3 or err4 or err5:
        return [err1 or err2 or err3 or err4 or err5]
    if sort_key is None:
        sort_key = "id"
    if sort_key not in SORT_KEYS:
        return ["ERR ARG"]
    selected = []
    for item in registry.exercises.values():
        if item.condition != condition:
            continue
        if item.level > max_level or item.impact > max_impact:
            continue
        selected.append(item)
    if sort_key == "level":
        selected.sort(key=lambda item: (item.level, item.ex_id))
    elif sort_key == "impact":
        selected.sort(key=lambda item: (item.impact, item.ex_id))
    else:
        selected.sort(key=lambda item: item.ex_id)
    selected = selected[:limit]
    lines = []
    for item in selected:
        lines.append("EX id=" + item.ex_id
                     + " name=" + item.name
                     + " condition=" + item.condition
                     + " level=" + str(item.level)
                     + " reps=" + str(item.reps)
                     + " hold=" + str(item.hold)
                     + " impact=" + str(item.impact))
    lines.append("COUNT " + str(len(selected)))
    return lines


def leaderboard(registry, k, condition):
    """Rank patients by score, adherence and id with deterministic ties."""
    candidates = []
    for patient, plan in registry.plans.items():
        exercise = registry.get_exercise(plan.ex_id)
        if exercise is None:
            continue
        if condition is not None and exercise.condition != condition:
            continue
        stats = metrics.summarize(registry, patient)
        if not stats:
            continue
        candidates.append((patient, stats))
    candidates.sort(key=lambda row: (-row[1]["score"], -row[1]["adherence"],
                                     row[0]))
    candidates = candidates[:k]
    lines = []
    for index, row in enumerate(candidates, 1):
        lines.append(metrics.format_rank(index, row[0], row[1]))
    if not lines:
        return ["ERR EMPTY"]
    return lines


def handle_leaderboard(registry, args):
    """Parse leaderboard scope arguments and dispatch the ranking."""
    bad = require_keys(args, ("k", "condition"), ())
    if bad:
        return [bad]
    k, err1 = parse_int(args, "k", False, 5, 1, 20)
    condition, err2 = read_id(args, "condition", False)
    if err1 or err2:
        return [err1 or err2]
    return leaderboard(registry, k, condition)
