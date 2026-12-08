"""Predicate filtering, range scans and deterministic top-K ranking."""
from typing import Dict, List, Optional, Tuple

from domain import ScaleEntity, entity_score, entity_span, intervals, parse_root
from lexer import bounded_int, lower_arg, require_keys, text_arg
from registry import Registry


def read_scale_filter(params: Dict[str, str]) -> Optional[str]:
    """Decode an optional validated scale name."""
    if "scale" not in params:
        return None
    scale = lower_arg(params, "scale")
    intervals(scale)
    return scale


def read_root_filter(params: Dict[str, str]) -> Optional[int]:
    """Decode an optional canonical root pitch."""
    if "root" not in params:
        return None
    return parse_root(text_arg(params, "root"))


def filter_entities(registry: Registry, params: Dict[str, str]) -> List[ScaleEntity]:
    """Filter by scale, root and inclusive semitone span bounds."""
    require_keys(params, ("scale", "root", "min_span", "max_span"))
    scale = read_scale_filter(params)
    root = read_root_filter(params)
    low = bounded_int(params, "min_span", 0, 11, 0)
    high = bounded_int(params, "max_span", 0, 11, 11)
    if low > high:
        from lexer import CommandError
        raise CommandError("RANGE")
    result = []
    for entity in registry.by_scale(scale):
        span = entity_span(entity)
        if root is not None and entity.root != root:
            continue
        if span < low or span > high:
            continue
        result.append(entity)
    return sorted(result, key=lambda item: item.id)


def rank_entities(registry: Registry, params: Dict[str, str]) -> Tuple[List[ScaleEntity], List[ScaleEntity], int]:
    """Return all matches, ranked top-K and the effective limit."""
    require_keys(params, ("scale", "root", "limit"))
    scale = read_scale_filter(params)
    root = read_root_filter(params)
    limit = bounded_int(params, "limit", 1, 20, 5)
    matches = []
    for entity in registry.by_scale(scale):
        if root is not None and entity.root != root:
            continue
        matches.append(entity)
    ordered = sorted(matches, key=lambda item: (-entity_score(item), item.id))
    return matches, ordered[:limit], limit
