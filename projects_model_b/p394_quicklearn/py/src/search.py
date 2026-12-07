"""Predicate scans, ranked filtering, and top-K leaderboard queries."""

from domain import parse_format, rank_key, render_item
from lexer import parse_int, parse_name


def collect_matches(repository, fields):
    """Apply optional inclusive predicates and return ranked matches."""
    selected = []
    wanted_id = parse_name(fields, "id", 24)
    wanted_category = parse_name(fields, "category", 20)
    wanted_level = parse_int(fields, "level", 1, 5)
    max_minutes = parse_int(fields, "max_minutes", 1, 600)
    min_rating = parse_int(fields, "min_rating", 0, 10000)
    wanted_format = parse_format(fields)
    for entry in repository.all_entries():
        if wanted_id is not None and entry.id != wanted_id:
            continue
        if wanted_category is not None and entry.category != wanted_category:
            continue
        if wanted_level is not None and entry.level != wanted_level:
            continue
        if max_minutes is not None and entry.minutes > max_minutes:
            continue
        if min_rating is not None and entry.rating < min_rating:
            continue
        if wanted_format is not None and entry.format != wanted_format:
            continue
        selected.append(entry)
    return sorted(selected, key=rank_key)


def execute_filter(repository, fields):
    """Render a FILTER response with its count and canonical item rows."""
    matches = collect_matches(repository, fields)
    lines = ["OK FILTER count=%d" % len(matches)]
    lines.extend(render_item(entry) for entry in matches)
    return lines, False


def execute_leaderboard(repository, fields):
    """Render a deterministic top-K ranking with one-based ranks."""
    top = parse_int(fields, "top", 1, 50, 5)
    category = parse_name(fields, "category", 20)
    eligible = repository.all_entries()
    if category is not None:
        eligible = [entry for entry in eligible if entry.category == category]
    ranked = sorted(eligible, key=rank_key)[:top]
    lines = ["OK LEADERBOARD count=%d" % len(ranked)]
    for position, entry in enumerate(ranked, 1):
        lines.append("RANK rank=%d id=%s score=%d"
                     % (position, entry.id, -rank_key(entry)[0]))
    return lines, False
