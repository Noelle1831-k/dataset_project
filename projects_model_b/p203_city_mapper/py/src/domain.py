"""Domain entities, status constants, and invariant builders for City Mapper."""
from __future__ import annotations

MODES = ("walk", "cycle", "bus", "rail")
STATUSES = ("open", "closed")
TEXT_CHARS = set("ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789_.:-")
MODE_SET = set(MODES)
STATUS_SET = set(STATUSES)


class CityError(Exception):
    """Protocol or domain failure carrying a stable ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def valid_id(value):
    """Validate a compact entity identifier."""
    if not value or len(value) > 12:
        return False
    if not (value[0].isalnum()):
        return False
    return all((ch.isalnum() or ch in "_-") for ch in value)


def checked_int(value, low, high):
    """Validate an already decoded integer against inclusive bounds."""
    if value is None or value < low or value > high:
        raise CityError("ARG")
    return value


def checked_mode(value):
    """Validate a transport mode token."""
    if value not in MODE_SET:
        raise CityError("ARG")
    return value


def checked_status(value):
    """Validate a route status token."""
    if value not in STATUS_SET:
        raise CityError("ARG")
    return value


def build_station(fields):
    """Construct a station after checking all structural invariants."""
    station_id = fields.get("id")
    if not valid_id(station_id):
        raise CityError("ARG")
    zone = checked_int(fields.get("zone"), 1, 10)
    hub = checked_int(fields.get("hub"), 0, 1)
    return {"id": station_id, "zone": zone, "hub": hub}


def build_route(fields):
    """Construct a route with normalized defaults and range checks."""
    route_id = fields.get("id")
    if not valid_id(route_id):
        raise CityError("ARG")
    origin = fields.get("from")
    target = fields.get("to")
    if not valid_id(origin) or not valid_id(target) or origin == target:
        raise CityError("ARG")
    mode = checked_mode(fields.get("mode"))
    minutes = checked_int(fields.get("minutes"), 1, 1440)
    distance = checked_int(fields.get("distance"), 1, 100000)
    fare = checked_int(fields.get("fare"), 0, 100000)
    emission = checked_int(fields.get("emission"), 0, 100000)
    traffic = checked_int(fields.get("traffic", 0), 0, 5000)
    return {
        "id": route_id,
        "from": origin,
        "to": target,
        "mode": mode,
        "minutes": minutes,
        "distance": distance,
        "fare": fare,
        "emission": emission,
        "traffic": traffic,
        "status": "open",
    }


def effective_minutes(route):
    """Apply the traffic basis-point surcharge using exact ceiling division."""
    return (route["minutes"] * (10000 + route["traffic"]) + 9999) // 10000
