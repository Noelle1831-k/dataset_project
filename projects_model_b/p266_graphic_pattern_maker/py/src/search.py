"""Predicate filtering, range scans, and deterministic top-K ordering."""
from lexer import LexError, decode_choice, decode_int, reject_unknown

FILTER_KEYS = {"motif", "blend", "min_scale", "max_scale", "min_opacity",
               "max_opacity", "min_score", "max_score", "sort", "order", "limit"}
SORT_KEYS = ("id", "score", "scale", "rotation", "opacity")
ORDERS = ("asc", "desc")


def _sort_value(pattern, key):
    """Resolve a sortable integer or lexical primary key."""
    return getattr(pattern, "pid" if key == "id" else key)


def select_patterns(registry, fields):
    """Apply validated predicates followed by stable multi-key sorting."""
    reject_unknown(fields, FILTER_KEYS)
    low_scale = decode_int(fields.get("min_scale", "0"), 0, 1000)
    high_scale = decode_int(fields.get("max_scale", "1000"), 0, 1000)
    low_opacity = decode_int(fields.get("min_opacity", "0"), 0, 10000)
    high_opacity = decode_int(fields.get("max_opacity", "10000"), 0, 10000)
    low_score = decode_int(fields.get("min_score", "0"), 0, 100000)
    high_score = decode_int(fields.get("max_score", "100000"), 0, 100000)
    if low_scale > high_scale or low_opacity > high_opacity or low_score > high_score:
        raise LexError("ERR_RANGE")
    motif = decode_choice(fields["motif"], ("dot", "stripe", "wave", "grid")) if "motif" in fields else None
    blend = decode_choice(fields["blend"], ("normal", "multiply", "screen")) if "blend" in fields else None
    sort_key = decode_choice(fields.get("sort", "id"), SORT_KEYS)
    order = decode_choice(fields.get("order", "asc"), ORDERS)
    limit = decode_int(fields.get("limit", "1000"), 1, 1000)
    matches = [p for p in registry.all()
               if (motif is None or p.motif == motif)
               and (blend is None or p.blend == blend)
               and low_scale <= p.scale <= high_scale
               and low_opacity <= p.opacity <= high_opacity
               and low_score <= p.score <= high_score]
    matches.sort(key=lambda p: p.pid)
    matches.sort(key=lambda p: _sort_value(p, sort_key), reverse=(order == "desc"))
    return matches, limit


def leaderboard(registry, fields):
    """Return the highest scores with opacity and identity tie-breaks."""
    reject_unknown(fields, {"k"})
    if "k" not in fields:
        raise LexError("ERR_ARG")
    k = decode_int(fields["k"], 1, 100)
    ranked = sorted(registry.all(), key=lambda p: (-p.score, -p.opacity, p.pid))[:k]
    return ranked
