"""Predicate filtering, multi-key ordering, and top-K leaderboard selection."""
import domain
import lexer


def filter_regions(registry, fields):
    """Validate FILTER arguments and return ordered matching territories."""
    terrain, err = lexer.enum_field(fields, "terrain", "any", ("any",) + domain.TERRAIN_NAMES)
    if err:
        return None, err
    owner, err = lexer.enum_field(fields, "owner", "any", ("any",) + domain.OWNER_NAMES)
    if err:
        return None, err
    min_value, err = lexer.int_field(fields, "min_value", 0, 0, 10_000)
    if err:
        return None, err
    max_defense, err = lexer.int_field(fields, "max_defense", 10_000, 0, 10_000)
    if err:
        return None, err
    sort_key, err = lexer.enum_field(fields, "sort", "id", ("id", "value", "defense"))
    if err:
        return None, err
    order, err = lexer.enum_field(fields, "order", "asc", ("asc", "desc"))
    if err:
        return None, err
    top, err = lexer.int_field(fields, "top", 0, 0, domain.MAX_REGIONS)
    if err:
        return None, err
    rows = [t for t in registry.all()
            if (terrain == "any" or t.terrain == terrain)
            and (owner == "any" or t.owner_name() == owner)
            and t.value >= min_value and t.defense <= max_defense]
    rows.sort(key=lambda t: t.tid)
    key_map = {"id": lambda t: t.tid, "value": lambda t: t.value,
               "defense": lambda t: t.defense}
    rows.sort(key=key_map[sort_key], reverse=(order == "desc"))
    if top > 0:
        rows = rows[:top]
    return rows, None


def leaderboard(registry, limit):
    """Top empire regions by value, with id ascending on equal values."""
    rows = registry.owned()
    rows.sort(key=lambda t: t.tid)
    rows.sort(key=lambda t: t.value, reverse=True)
    return rows[:limit]


def filter_lines(rows):
    """Render a filter result: count header, canonical rows, total footer."""
    lines = [f"FILTER COUNT={len(rows)}"]
    for territory in rows:
        lines.append(domain.territory_token(territory))
    total_value = sum(t.value for t in rows)
    total_defense = sum(t.defense for t in rows)
    lines.append(f"TOTAL VALUE={total_value} DEFENSE={total_defense}")
    return lines
