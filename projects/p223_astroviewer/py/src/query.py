"""Trigonometry, predicate matching and the visibility scan."""

from parser import lower, starts_with
from store import idiv, normalize_deg

SCALE = 1000000
DEG = 1000


def sin_scaled(angle_mdeg):
    """Integer Bhaskara sine of an angle in milli-degrees, scaled by 1e6."""
    x = normalize_deg(angle_mdeg, 360000)
    sign = 1
    if x >= 180000:
        x -= 180000
        sign = -1
    deg = x // DEG
    f = deg * (180 - deg)
    num = 4 * f * SCALE
    den = 40500 - f
    return sign * (num // den)


def cos_scaled(angle_mdeg):
    """Cosine via the sine table shifted by a quarter turn."""
    return sin_scaled(angle_mdeg + 90000)


def hour_angle(lst_mdeg, ra_mdeg):
    """Signed hour angle folded into [-180000, 180000]."""
    diff = normalize_deg(lst_mdeg - ra_mdeg, 360000)
    if diff > 180000:
        diff -= 360000
    return diff


def altitude_mdeg(observer, obj):
    """Deterministic altitude proxy in milli-degrees for one object."""
    ha = hour_angle(observer.lst_mdeg(), obj["ra"])
    term_a = idiv(sin_scaled(obj["dec"]) * sin_scaled(observer.lat), SCALE)
    term_b = idiv(cos_scaled(obj["dec"]) * cos_scaled(observer.lat), SCALE)
    term_b = idiv(term_b * cos_scaled(ha), SCALE)
    sin_alt = term_a + term_b
    return idiv(sin_alt * 57296, SCALE)


def matches(obj, needle):
    """Prefix match on name/constellation, exact match on kind."""
    if starts_with(lower(obj["name"]), needle):
        return True
    if starts_with(lower(obj["const"]), needle):
        return True
    if lower(obj["kind"]) == needle:
        return True
    return False


def search(catalog, token):
    """Ids of every object matching the lowercased token, ascending."""
    needle = lower(token)
    hits = []
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is None:
            continue
        if matches(obj, needle):
            hits.append(oid)
    return hits


def visible(catalog, observer, min_alt, max_mag):
    """Objects above the altitude floor and brighter than the magnitude cap."""
    hits = []
    for oid in catalog.ids():
        obj = catalog.find(oid)
        if obj is None:
            continue
        if obj["mag"] > max_mag:
            continue
        alt = altitude_mdeg(observer, obj)
        if alt < min_alt:
            continue
        hits.append((oid, alt))
    hits.sort(key=lambda pair: (-pair[1], pair[0]))
    return hits
