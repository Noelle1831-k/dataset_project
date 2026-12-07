"""Predicate filtering, multi-key ordering and top-K leaderboard rendering."""

import lexer

RANK_ALLOWED = ("k", "type", "minposture", "maxrisk")
RANK_DEFAULT_K = 5
RANK_MAX_K = 50


def matches(device, dev_type, min_posture, max_risk):
    """Evaluate the optional RANK predicates against one device."""
    if dev_type is not None and device.dev_type != dev_type:
        return False
    if min_posture is not None and device.posture < min_posture:
        return False
    if max_risk is not None and device.risk > max_risk:
        return False
    return True


def collect(devices, dev_type, min_posture, max_risk):
    """Return devices passing every supplied predicate."""
    rows = []
    for device in devices:
        if matches(device, dev_type, min_posture, max_risk):
            rows.append(device)
    return rows


def order(rows):
    """Sort by risk desc, threat count desc, then identifier asc."""
    return sorted(rows, key=lambda d: (-d.risk, -d.threats, d.dev_id))


def rank(devices, dev_type, min_posture, max_risk, k):
    """Filter, order and cut the leaderboard, reporting the matched total."""
    matched = collect(devices, dev_type, min_posture, max_risk)
    rows = order(matched)[:k]
    return {"rows": rows, "total": len(matched)}


def parse_bounds(fields):
    """Decode the optional RANK bound fields into (values, err)."""
    bounds = {"type": None, "minposture": None, "maxrisk": None, "k": RANK_DEFAULT_K}
    if "type" in fields:
        if fields["type"] not in ("laptop", "mobile", "server"):
            return None, "ARG"
        bounds["type"] = fields["type"]
    for key in ("minposture", "maxrisk"):
        if key in fields:
            value = lexer.decode_int(fields[key])
            if value is None:
                return None, "ARG"
            ceiling = 100 if key == "minposture" else 10000
            if value > ceiling:
                return None, "RANGE"
            bounds[key] = value
    if "k" in fields:
        value = lexer.decode_int(fields["k"])
        if value is None:
            return None, "ARG"
        if value < 1 or value > RANK_MAX_K:
            return None, "RANGE"
        bounds["k"] = value
    return bounds, None


def render(rows, total):
    """Render leaderboard lines plus the matched-count footer."""
    if not rows:
        return ["RANK EMPTY"]
    lines = []
    position = 1
    for device in rows:
        lines.append(
            "RANK %d id=%s risk=%d threats=%d posture=%d"
            % (position, device.dev_id, device.risk, device.threats, device.posture)
        )
        position += 1
    lines.append("RANK TOTAL %d" % total)
    return lines
