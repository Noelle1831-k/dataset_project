"""Predicate filtering, deterministic ordering and top-K selection."""

from lexer import decode_int


class FilterSpec:
    """Normalized FILTER request without session-dependent bounds."""

    def __init__(self):
        self.player = None
        self.minimum = 0
        self.maximum = 1000000
        self.descending = False
        self.limit = 100

    def validate_for(self, players):
        """Check player, range and limit against the active session."""
        if self.player is not None and not 1 <= self.player <= players:
            return False
        if self.minimum > self.maximum:
            return False
        return 1 <= self.limit <= 1000


def parse_filter(tokens, split_pairs):
    """Parse optional FILTER key=value tokens and validate local values."""
    pairs, error = split_pairs(tokens, {"player", "min", "max", "order", "limit"})
    if error:
        return None, error
    spec = FilterSpec()
    for key, raw in pairs.items():
        if key == "order":
            if raw not in ("asc", "desc"):
                return None, "ARG"
            spec.descending = raw == "desc"
            continue
        number = decode_int(raw)
        if number is None:
            return None, "ARG"
        if key == "player":
            spec.player = number
        elif key == "min":
            spec.minimum = number
        elif key == "max":
            spec.maximum = number
        else:
            spec.limit = number
    return spec, None


def matches(record, spec):
    """Apply inclusive player and total-range predicates."""
    if spec.player is not None and record["player"] != spec.player:
        return False
    return spec.minimum <= record["total"] <= spec.maximum


def ordered(records, descending):
    """Sort by total then sequence, preserving ascending tie order."""
    rows = sorted(records, key=lambda item: item["seq"])
    rows.sort(key=lambda item: item["total"], reverse=descending)
    return rows


def select(records, spec):
    """Filter, order and cap candidate roll records."""
    candidates = [item for item in records if matches(item, spec)]
    return ordered(candidates, spec.descending)[: spec.limit]


def render_selection(rows):
    """Format a count header followed by canonical ROW records."""
    lines = ["OK FILTER count={}".format(len(rows))]
    for row in rows:
        dice = ",".join(str(value) for value in row["dice"])
        lines.append(
            "ROW seq={} player={} round={} dice={} total={}".format(
                row["seq"], row["player"], row["round"], dice, row["total"]
            )
        )
    return lines
