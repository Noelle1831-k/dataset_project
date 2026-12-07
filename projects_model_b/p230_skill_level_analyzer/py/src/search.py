"""Predicate filtering, multi-key sorting, and top-K ranking."""

from lexer import check_keys, parse_int

MODES = {"all", "ready", "training", "blocked"}
SORT_FIELDS = {"id", "score", "attr", "complexity", "progression"}
ORDERS = {"asc", "desc"}
QUERY_KEYS = {
    "mode", "min_attr", "max_complexity", "min_progression",
    "sort", "order", "limit",
}


def _field_value(skill, field):
    """Extract the integer or identity sort key for one field."""
    if field == "id":
        return skill.skill
    if field == "score":
        return skill.score()
    if field == "attr":
        return skill.attr
    if field == "complexity":
        return skill.complexity
    return skill.progression


def query(registry, values):
    """Filter, order, limit, and format a skill listing."""
    if not check_keys(values, QUERY_KEYS):
        return ["ERR ARG"]
    mode = values.get("mode", "all").lower()
    sort_field = values.get("sort", "score").lower()
    order = values.get("order", "desc").lower()
    if mode not in MODES or sort_field not in SORT_FIELDS or order not in ORDERS:
        return ["ERR ARG"]
    min_attr = parse_int(values.get("min_attr", "0"), 0, 100)
    max_complexity = parse_int(values.get("max_complexity", "10"), 1, 10)
    min_progression = parse_int(values.get("min_progression", "0"), 0, 100)
    limit = parse_int(values.get("limit", "100"), 1, 100)
    if None in (min_attr, max_complexity, min_progression, limit):
        return ["ERR ARG"]
    items = []
    for skill in registry.all_items():
        if mode != "all" and skill.status().lower() != mode:
            continue
        if skill.attr < min_attr or skill.complexity > max_complexity:
            continue
        if skill.progression < min_progression:
            continue
        items.append(skill)
    items.sort(key=lambda item: item.skill)
    items.sort(key=lambda item: _field_value(item, sort_field),
               reverse=(order == "desc"))
    items = items[:limit]
    rows = [f"RESULT count={len(items)}"]
    for skill in items:
        rows.append(
            f"SKILL {skill.skill} score={skill.score()} status={skill.status()} "
            f"attr={skill.attr} complexity={skill.complexity} "
            f"progression={skill.progression}"
        )
    return rows


def leaderboard(registry, values):
    """Return the highest difficulty ratings with stable id tie-breaking."""
    if not check_keys(values, {"top"}):
        return ["ERR ARG"]
    top = parse_int(values.get("top", ""), 1, 100)
    if top is None:
        return ["ERR ARG"]
    items = registry.all_items()
    items.sort(key=lambda item: item.skill)
    items.sort(key=lambda item: item.score(), reverse=True)
    rows = []
    for position, skill in enumerate(items[:top], start=1):
        rows.append(
            f"RANK {position} {skill.skill} score={skill.score()} "
            f"status={skill.status()}"
        )
    return rows
