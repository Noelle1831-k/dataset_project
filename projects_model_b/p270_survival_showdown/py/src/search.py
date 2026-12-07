"""Filtering, sorting, tie-breaking and top-K selection."""
from domain import KINDS
from lexer import check_keys, parse_choice, parse_int
from metrics import render_enemy, render_filter_header

SORT_KEYS = ("id", "hp", "threat", "sector")


def parse_filter_args(tokens):
    """Validate filter arguments and return a normalized options tuple."""
    err = check_keys(tokens, ("mode", "key", "value"),
                     ("sort", "order", "limit"))
    if err:
        return None, err
    key = tokens["key"]
    if key not in ("kind", "state", "sector"):
        return None, "BAD_ARG"
    value = tokens["value"]
    if key == "kind":
        parsed, err = parse_choice(value, KINDS)
    elif key == "state":
        parsed, err = parse_choice(value, ("active", "down"))
    else:
        parsed, err = parse_int(value, 0, 9)
    if err:
        return None, err
    sort_key = tokens.get("sort", "id")
    if sort_key not in SORT_KEYS:
        return None, "BAD_ARG"
    order = tokens.get("order", "asc")
    if order not in ("asc", "desc"):
        return None, "BAD_ARG"
    limit, err = parse_int(tokens.get("limit", "20"), 1, 50)
    if err:
        return None, err
    return (key, parsed, sort_key, order, limit), None


def entity_matches(enemy, key, value):
    """Evaluate one predicate without truthiness shortcuts."""
    if key == "kind":
        return enemy.kind == value
    if key == "state":
        return enemy.state_word() == value
    return enemy.sector == value


def sort_entities(enemies, sort_key, order):
    """Stable two-pass sort keeps id ascending for every primary tie."""
    def primary(enemy):
        if sort_key == "hp":
            return enemy.hp
        if sort_key == "threat":
            return enemy.threat
        if sort_key == "sector":
            return enemy.sector
        return enemy.ident

    ranked = sorted(enemies, key=lambda enemy: enemy.ident)
    ranked.sort(key=primary, reverse=(order == "desc"))
    return ranked


def build_filter(registry, tokens):
    """Return rendered filter lines or an exact error code."""
    options, err = parse_filter_args(tokens)
    if err:
        return [], err
    key, value, sort_key, order, limit = options
    matches = [enemy for enemy in registry.all()
               if entity_matches(enemy, key, value)]
    ranked = sort_entities(matches, sort_key, order)
    shown = ranked[:limit]
    lines = [render_filter_header(len(matches), len(shown), registry.total())]
    lines.extend(render_enemy(enemy) for enemy in shown)
    return lines, None
