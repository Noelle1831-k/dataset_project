"""Listing, filtering and single-line state reports."""

from store import kind_order


def filter_kind(rows, kind):
    """Keep only rows of one type; None means every type."""
    if kind is None:
        return list(rows)
    kept = []
    for row in rows:
        if row.kind == kind:
            kept.append(row)
    return kept


def sort_by_name(rows):
    ordered = sorted(rows, key=lambda item: item.name)
    return ordered


def find_top(rows, scorer):
    """Highest score wins; equal scores go to the lexicographically first name."""
    best = None
    best_score = -1
    for row in rows:
        value = scorer(row)
        if value > best_score:
            best = row
            best_score = value
        elif value == best_score and best is not None and row.name < best.name:
            best = row
    return best


def state_line(kingdom, score):
    return (
        f"STATE tick={kingdom.tick} gold={kingdom.gold} food={kingdom.food} "
        f"stone={kingdom.stone} prestige={kingdom.prestige} "
        f"defense={kingdom.defense} army={kingdom.army} "
        f"buildings={len(kingdom.buildings)} score={score}"
    )


def list_lines(kingdom, scorer, kind=None):
    rows = filter_kind(kingdom.buildings, kind)
    rows = sort_by_name(rows)
    lines = []
    for row in rows:
        lines.append(f"LIST {row.name} {row.kind} L{row.level} score={scorer(row)}")
    lines.append(f"END count={len(rows)}")
    return lines


def type_report_lines(kingdom):
    """Per-type counts in canonical order, skipping unused types."""
    lines = []
    rows = sorted(kingdom.buildings, key=lambda item: kind_order(item.kind))
    index = 0
    while index < len(rows):
        kind = rows[index].kind
        count = 0
        levels = 0
        cursor = index
        while cursor < len(rows) and rows[cursor].kind == kind:
            count += 1
            levels += rows[cursor].level
            cursor += 1
        lines.append(f"TYPE {kind} count={count} levels={levels}")
        index = cursor
    return lines
