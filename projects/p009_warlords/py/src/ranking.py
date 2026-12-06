"""Deterministic multi-key province ranking and top-K selection."""

import analytics
import parser
import store


def score(province):
    """Combine troops, treasury and terrain into an exact integer score."""
    return (province["troops"] * 10 + province["gold"]
            + store.score_bonus(province["terrain"]))


def _candidates(world, owner):
    """Collect provinces eligible for a ranking query."""
    rows = []
    for province in world["provinces"]:
        if owner is not None and province["owner"] != owner:
            continue
        rows.append(province)
    return rows


def rank_provinces(world, limit, owner=None):
    """Sort by descending score then ascending id and take at most limit."""
    rows = _candidates(world, owner)
    rows.sort(key=lambda province: (-score(province), province["id"]))
    if limit < len(rows):
        return rows[:limit]
    return rows


def rank_command(world, tokens):
    """Validate a RANK request and return its ranking plus statistics lines."""
    if len(tokens) < 2 or len(tokens) > 3:
        return False, ["ERR ARGS"]
    limit = parser.parse_positive(tokens[1])
    if limit is None:
        return False, ["ERR TROOPS"]
    owner = None
    if len(tokens) == 3:
        owner = tokens[2]
        if not parser.is_ident(owner):
            return False, ["ERR OWNER"]
    rows = rank_provinces(world, limit, owner)
    lines = []
    position = 1
    for province in rows:
        lines.append("RANK %d %d %d" % (
            position, province["id"], score(province)))
        position += 1
    lines.append(analytics.stats_line(world, owner))
    return True, lines
