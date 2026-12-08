"""Predicate filtering and deterministic multi-key ranking."""

import lexer

FILTER_KEYS = {"id", "min_len", "max_len", "generated", "min_score",
               "has_symbols", "ambiguous"}


def filter_recipes(registry, values):
    """Return matching recipes ordered by id after validating filter keys."""
    lexer.reject_unknown(values, FILTER_KEYS)
    wanted_id = lexer.parse_id(values, "id", required=False)
    min_len = lexer.parse_int(values, "min_len", 0, 128, 0)
    max_len = lexer.parse_int(values, "max_len", 0, 128, 128)
    min_score = lexer.parse_int(values, "min_score", 0, 1000000000, 0)
    generated = lexer.parse_bool(values, "generated", False, None)
    has_symbols = lexer.parse_bool(values, "has_symbols", False, None)
    ambiguous = lexer.parse_bool(values, "ambiguous", False, None)
    if min_len > max_len:
        raise lexer.LexError("E_RANGE", "min_len exceeds max_len")
    matches = []
    for recipe in registry.all_recipes():
        if wanted_id is not None and recipe.rid != wanted_id:
            continue
        if recipe.length < min_len or recipe.length > max_len:
            continue
        if generated is not None and int(recipe.generated) != generated:
            continue
        if min_score > 0 and recipe.score < min_score:
            continue
        if has_symbols is not None and recipe.symbols != has_symbols:
            continue
        if ambiguous is not None and recipe.ambiguous != ambiguous:
            continue
        matches.append(recipe)
    return matches


def rank_recipes(registry, values, limit):
    """Order every recipe by score, length and id using stable tie-breaks."""
    recipes = registry.all_recipes()
    if not recipes:
        raise lexer.LexError("E_EMPTY", "no recipes to rank")
    ordered = sorted(recipes, key=lambda item: (-item.score,
                                                -item.length, item.rid))
    return ordered[:limit]


def scan_ids(registry, prefix):
    """Return ids sharing a textual prefix, used by aggregate counters."""
    found = []
    for recipe in registry.all_recipes():
        if recipe.rid.startswith(prefix):
            found.append(recipe.rid)
    return found
