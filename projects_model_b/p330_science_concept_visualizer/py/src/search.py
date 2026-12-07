"""Predicate filtering, multi-key ordering, and top-K leaderboard queries."""
from domain import DomainError, FIELD_SET, SORTS, normalize_id
from lexer import LexError, parse_int, parse_pairs, parse_range

FILTER_KEYS = {
    "id", "field", "mindepth", "maxdepth", "mindifficulty", "maxdifficulty",
    "sort", "limit",
}


def build_criteria(tokens):
    """Decode FILTER options and apply stable defaults."""
    pairs = parse_pairs(tokens, FILTER_KEYS)
    criteria = {
        "id": None, "field": None, "minDepth": 1, "maxDepth": 8,
        "minDifficulty": 1, "maxDifficulty": 100, "sort": "score", "limit": 20,
    }
    if "id" in pairs:
        criteria["id"] = normalize_id(pairs["id"])
    if "field" in pairs:
        field = pairs["field"].upper()
        if field not in FIELD_SET:
            raise DomainError("FIELD")
        criteria["field"] = field
    bounds = (
        ("mindepth", "minDepth", 0, 8),
        ("maxdepth", "maxDepth", 0, 8),
        ("mindifficulty", "minDifficulty", 0, 100),
        ("maxdifficulty", "maxDifficulty", 0, 100),
    )
    for key, field, lower, upper in bounds:
        if key in pairs:
            value = parse_range(pairs[key], lower, upper)
            if value is None:
                raise LexError("BAD_ARG")
            criteria[field] = value
    if criteria["minDepth"] > criteria["maxDepth"]:
        raise DomainError("RANGE")
    if criteria["minDifficulty"] > criteria["maxDifficulty"]:
        raise DomainError("RANGE")
    if "limit" in pairs:
        value = parse_range(pairs["limit"], 1, 100)
        if value is None:
            raise LexError("BAD_ARG")
        criteria["limit"] = value
    if "sort" in pairs:
        value = pairs["sort"].lower()
        if value not in SORTS:
            raise LexError("BAD_ARG")
        criteria["sort"] = value
    return criteria


def _matches(concept, criteria):
    """Apply all inclusive predicates to one concept."""
    if criteria["id"] is not None and concept.concept_id != criteria["id"]:
        return False
    if criteria["field"] is not None and concept.field_name != criteria["field"]:
        return False
    if not criteria["minDepth"] <= concept.depth <= criteria["maxDepth"]:
        return False
    if not criteria["minDifficulty"] <= concept.difficulty <= criteria["maxDifficulty"]:
        return False
    return True


def sort_key(mode):
    """Return a deterministic multi-key function for a sort mode."""
    if mode == "score":
        return lambda item: (-item.score, item.concept_id)
    if mode == "id":
        return lambda item: (item.concept_id,)
    if mode == "depth":
        return lambda item: (-item.depth, item.concept_id)
    return lambda item: (item.difficulty, item.concept_id)


def filter_concepts(registry, tokens):
    """Return total matches, visible rows, and the selected sort mode."""
    criteria = build_criteria(tokens)
    matched = [item for item in registry.all_items() if _matches(item, criteria)]
    ordered = sorted(matched, key=sort_key(criteria["sort"]))
    visible = ordered[:criteria["limit"]]
    return len(matched), visible, criteria["sort"]


def leaderboard(registry, tokens):
    """Return the highest-scoring concepts with id-based tie-breaking."""
    if len(tokens) != 2:
        raise LexError("ARGS")
    limit = parse_int(tokens[1])
    if limit is None or not 1 <= limit <= 100:
        raise LexError("BAD_ARG")
    ordered = sorted(registry.all_items(), key=lambda item: (-item.score, item.concept_id))
    return ordered[:limit]
