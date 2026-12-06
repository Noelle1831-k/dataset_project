"""Create / update / delete transitions plus observer configuration."""

from store import copy_object, new_object

RA_MAX = 359999
DEC_MIN = -90000
DEC_MAX = 90000
MAG_MIN = -30000
MAG_MAX = 30000
LAT_MIN = -90000
LAT_MAX = 90000
LON_MIN = -180000
LON_MAX = 180000
UTC_MIN = 0
UTC_MAX = 1439

UPDATABLE = ("ra", "dec", "mag", "name", "kind", "const")

FIELD_RANGES = {
    "ra": (0, RA_MAX),
    "dec": (DEC_MIN, DEC_MAX),
    "mag": (MAG_MIN, MAG_MAX),
}


def valid_coords(ra, dec, mag):
    """Range guard for the three numeric sky coordinates."""
    if ra < 0 or ra > RA_MAX:
        return False
    if dec < DEC_MIN or dec > DEC_MAX:
        return False
    if mag < MAG_MIN or mag > MAG_MAX:
        return False
    return True


def add_object(catalog, history, obj):
    """Insert a new object, recording an empty before-image."""
    if catalog.find(obj["id"]) is not None:
        return "EXISTS"
    if catalog.full():
        return "FULL"
    history.record(obj["id"], None)
    if not catalog.insert(copy_object(obj)):
        return "FULL"
    return None


def delete_object(catalog, history, oid):
    """Remove an object, preserving it in the undo stack."""
    target = catalog.find(oid)
    if target is None:
        return "NOT_FOUND"
    history.record(oid, copy_object(target))
    catalog.remove(oid)
    return None


def field_range(field):
    """Return the inclusive bounds for a numeric updatable field."""
    if field in FIELD_RANGES:
        return FIELD_RANGES[field]
    return None


def update_object(catalog, history, oid, field, text_value, int_value):
    """Patch one field; numeric fields arrive pre-parsed."""
    target = catalog.find(oid)
    if target is None:
        return "NOT_FOUND"
    if field not in UPDATABLE:
        return "ARG"
    bounds = field_range(field)
    if bounds is not None:
        if int_value is None:
            return "ARG"
        low, high = bounds
        if int_value < low or int_value > high:
            return "RANGE"
    elif field in ("name", "const"):
        if text_value is None or len(text_value) == 0:
            return "ARG"
    history.record(oid, copy_object(target))
    if bounds is not None:
        target[field] = int_value
    else:
        target[field] = text_value
    return None


def configure_observer(observer, lat, lon, utc):
    """Validate and store the observer location and clock."""
    if lat < LAT_MIN or lat > LAT_MAX:
        return "RANGE"
    if lon < LON_MIN or lon > LON_MAX:
        return "RANGE"
    if utc < UTC_MIN or utc > UTC_MAX:
        return "RANGE"
    observer.configure(lat, lon, utc)
    return None


def build_object(oid, name, kind, ra, dec, mag, const):
    """Factory wrapper kept close to the validation helpers."""
    return new_object(oid, name, kind, ra, dec, mag, const)
