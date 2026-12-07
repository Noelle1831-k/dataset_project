"""Predicate filtering, multi-key ordering and bounded result output."""
from functools import cmp_to_key
from domain import EFFECTS, MAX_CLIPS, MAX_TIME, TRACKS, KINDS, DomainError
from lexer import LexError, int_field, parse_kv


def _compare(left, right, key, descending):
    """Compare clips by primary key then stable start/id tie-breakers."""
    lv = left[1]
    rv = right[1]
    if key == "start":
        a, b = lv.start, rv.start
    elif key == "dur":
        a, b = lv.duration, rv.duration
    elif key == "id":
        a, b = lv.ident, rv.ident
    elif key == "effect":
        a, b = lv.effect, rv.effect
    else:
        a, b = lv.asset, rv.asset
    outcome = (a > b) - (a < b)
    if outcome:
        return -outcome if descending else outcome
    if lv.start != rv.start:
        return -1 if lv.start < rv.start else 1
    if lv.ident == rv.ident:
        return 0
    return -1 if lv.ident < rv.ident else 1


def _matches(registry, pair, kind, effect, low, high, track):
    """Apply the independent inclusive predicates to one clip."""
    clip = pair[1]
    asset = registry.assets.get(clip.asset)
    if asset is None:
        return False
    if kind is not None and asset.kind != kind:
        return False
    if effect is not None and clip.effect != effect:
        return False
    if track is not None and clip.track != track:
        return False
    if low is not None and clip.duration < low:
        return False
    if high is not None and clip.duration > high:
        return False
    return True


def select_clips(registry, values):
    """Filter, order and truncate registry clips according to query values."""
    if "kind" in values and values["kind"] not in KINDS:
        raise LexError("SYNTAX")
    if "effect" in values and values["effect"] not in EFFECTS:
        raise LexError("SYNTAX")
    if "track" in values and values["track"] not in TRACKS:
        raise LexError("SYNTAX")
    sort_key = values.get("sort", "start")
    if sort_key not in ("start", "dur", "id", "effect", "asset"):
        raise LexError("SYNTAX")
    order = values.get("order", "asc")
    if order not in ("asc", "desc"):
        raise LexError("SYNTAX")
    low = int_field(values, "min", None, 0, MAX_TIME) if "min" in values else None
    high = int_field(values, "max", None, 0, MAX_TIME) if "max" in values else None
    if low is not None and high is not None and low > high:
        raise LexError("RANGE")
    limit = int_field(values, "limit", MAX_CLIPS, 0, MAX_CLIPS)
    pairs = [(ident, registry.clips[ident]) for ident in registry.order
             if ident in registry.clips]
    pairs = [pair for pair in pairs if _matches(
        registry, pair, values.get("kind"), values.get("effect"),
        low, high, values.get("track"))]
    pairs.sort(key=cmp_to_key(
        lambda a, b: _compare(a, b, sort_key, order == "desc")))
    return pairs[:limit]


def render_clip(registry, clip):
    """Render one stable key=value clip record."""
    asset = registry.assets[clip.asset]
    return ("CLIP id=%s asset=%s kind=%s track=%s start=%d dur=%d "
            "effect=%s strength=%d gain=%d" %
            (clip.ident, clip.asset, asset.kind, clip.track, clip.start,
             clip.duration, clip.effect, clip.strength, clip.gain))


def run_filter(registry, tokens):
    """Execute FILTER and return its header plus zero or more clip lines."""
    values = parse_kv(tokens, ("kind", "effect", "min", "max", "track",
                               "sort", "order", "limit"), ())
    selected = select_clips(registry, values)
    lines = ["OK FILTER count=%d" % len(selected)]
    for _ident, clip in selected:
        lines.append(render_clip(registry, clip))
    return lines
