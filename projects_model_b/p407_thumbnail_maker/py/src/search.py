"""Predicate filtering and deterministic leaderboard queries."""

from domain import FILTERS, STYLES
from lexer import in_range, parse_int, parse_key_value


def filter_projects(registry, tokens):
    """Return projects matching all supplied inclusive predicates."""
    choices = {"state", "style", "filter", "min_width", "max_width",
               "min_height", "max_height", "min_score", "max_score"}
    predicates, seen = {}, set()
    for token in tokens:
        pair = parse_key_value(token)
        if pair is None or pair[0] in seen or pair[0] not in choices:
            return False, "ARG", []
        key, value = pair
        seen.add(key)
        if key == "state" and value in ("DRAFT", "READY"):
            predicates[key] = value
        elif key in ("style", "filter"):
            allowed = STYLES if key == "style" else FILTERS
            if value not in allowed:
                return False, "ARG", []
            predicates[key] = value
        else:
            ceiling = 10000 if "score" in key else 4096
            number = parse_int(value)
            if not in_range(number, 0, ceiling):
                return False, "ARG", []
            predicates[key] = number
    selected = []
    for item in registry.ordered():
        if "state" in predicates and item.state != predicates["state"]:
            continue
        if "style" in predicates and item.style != predicates["style"]:
            continue
        if "filter" in predicates and item.filter_name != predicates["filter"]:
            continue
        if "min_width" in predicates and item.width < predicates["min_width"]:
            continue
        if "max_width" in predicates and item.width > predicates["max_width"]:
            continue
        if "min_height" in predicates and item.height < predicates["min_height"]:
            continue
        if "max_height" in predicates and item.height > predicates["max_height"]:
            continue
        if "min_score" in predicates and item.score < predicates["min_score"]:
            continue
        if "max_score" in predicates and item.score > predicates["max_score"]:
            continue
        selected.append(item)
    if not selected:
        return False, "EMPTY", []
    selected.sort(key=lambda item: (-item.score, item.ident))
    lines = [f"ITEM id={item.ident} width={item.width} height={item.height} "
             f"style={item.style} filter={item.filter_name} state={item.state} "
             f"score={item.score}" for item in selected]
    return True, "", lines


def leaderboard(registry, tokens):
    """Rank READY projects by score or area with an ID tie-break."""
    if len(tokens) == 0 or len(tokens) > 2:
        return False, "SYNTAX", []
    limit = parse_int(tokens[0])
    if not in_range(limit, 1, 50):
        return False, "ARG", []
    sort_key = "score"
    if len(tokens) == 2:
        pair = parse_key_value(tokens[1])
        if pair is None or pair[0] != "sort" or pair[1] not in ("score", "area"):
            return False, "ARG", []
        sort_key = pair[1]
    ready = [item for item in registry.ordered() if item.state == "READY"]
    if not ready:
        return False, "EMPTY", []
    if sort_key == "score":
        ready.sort(key=lambda item: (-item.score, item.ident))
    else:
        ready.sort(key=lambda item: (-(item.width * item.height), item.ident))
    lines = []
    for index, item in enumerate(ready[:limit], 1):
        area = item.width * item.height
        lines.append(f"RANK rank={index} id={item.ident} score={item.score} area={area}")
    return True, "", lines
