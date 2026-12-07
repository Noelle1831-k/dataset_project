"""Predicate filtering, multi-key ordering and top-K leaderboards."""

from domain import CLASSES, LANGS, classify, efficiency
from lexer import TokenError, decode_int

SORTS = ("id", "eff", "time", "space")
METRICS = ("eff", "time", "space")
ORDERS = ("asc", "desc")


def read_spec(fields):
    """Decode FILTER options into a canonical specification dict."""
    spec = {"lang": None, "class": None, "min_eff": None, "max_eff": None,
            "sort": "id", "order": "asc"}
    for key, value in fields.items():
        if key == "lang":
            upper = value.upper()
            if upper not in LANGS:
                raise TokenError("BAD_ARG")
            spec["lang"] = upper
        elif key == "class":
            upper = value.upper()
            if upper not in CLASSES:
                raise TokenError("BAD_ARG")
            spec["class"] = upper
        elif key in ("min_eff", "max_eff"):
            spec[key] = decode_int(value, 0, 10_000)
        elif key == "sort":
            lower = value.lower()
            if lower not in SORTS:
                raise TokenError("BAD_ARG")
            spec["sort"] = lower
        elif key == "order":
            lower = value.lower()
            if lower not in ORDERS:
                raise TokenError("BAD_ARG")
            spec["order"] = lower
        else:
            raise TokenError("BAD_ARG")
    if spec["min_eff"] is not None and spec["max_eff"] is not None:
        if spec["min_eff"] > spec["max_eff"]:
            raise TokenError("BAD_ARG")
    return spec


def accepts(record, spec):
    """Evaluate the composed predicate with short-circuit guards."""
    score = efficiency(record)
    if spec["lang"] is not None and record.lang != spec["lang"]:
        return False
    if spec["class"] is not None and classify(record.time) != spec["class"]:
        return False
    if spec["min_eff"] is not None and score < spec["min_eff"]:
        return False
    if spec["max_eff"] is not None and score > spec["max_eff"]:
        return False
    return True


def sort_value(record, key):
    """Project one record onto the requested ordering key."""
    if key == "id":
        return record.rid
    if key == "eff":
        return efficiency(record)
    if key == "time":
        return record.time
    return record.space


def select(records, spec):
    """Filter then order; ties always resolve by ascending id."""
    kept = [rec for rec in records if accepts(rec, spec)]
    key = spec["sort"]
    sign = -1 if spec["order"] == "desc" else 1
    kept.sort(key=lambda rec: (sign * sort_value(rec, key), rec.rid))
    return kept


def leaderboard(records, metric, top):
    """Top-K by metric desc, then eff desc, time asc, space asc, id asc."""
    ranked = sorted(records, key=lambda rec: (
        -sort_value(rec, metric), -efficiency(rec), rec.time, rec.space, rec.rid))
    return ranked[:top]


def read_board_args(fields):
    """Decode `top=` and optional `metric=` for LEADERBOARD."""
    if "top" not in fields:
        raise TokenError("BAD_ARG")
    top = decode_int(fields["top"], 1, 1_000)
    metric = "eff"
    if "metric" in fields:
        candidate = fields["metric"].lower()
        if candidate not in METRICS:
            raise TokenError("BAD_ARG")
        metric = candidate
    for key in fields:
        if key not in ("top", "metric"):
            raise TokenError("BAD_ARG")
    return top, metric
