"""Single-vehicle inspection commands and status helpers."""

from parser import STATUS_NAMES, parse_count, parse_word
from mutations import READY, RACING, FINISHED, RETIRED
from mutations import ERR_ARGS, ERR_ID, ERR_NOENT


def status_name(vehicle):
    code = vehicle["status"]
    if code < 0 or code >= len(STATUS_NAMES):
        return "unknown"
    return STATUS_NAMES[code]


def is_active(vehicle):
    return vehicle["status"] == RACING or vehicle["status"] == READY


def progress(vehicle, cap):
    """Completion ratio in basis points, safe against a zero cap."""
    if cap <= 0:
        return 0
    value = vehicle["done"] * 10000 // cap
    if value > 10000:
        return 10000
    return value


def describe(vehicle):
    return "VEH %s %s %d %d %d %d %d %d %s" % (
        vehicle["vid"],
        vehicle["name"],
        vehicle["power"],
        vehicle["mass"],
        vehicle["tire"],
        vehicle["damage"],
        vehicle["done"],
        vehicle["total_ms"],
        status_name(vehicle),
    )


def do_query(store, tokens):
    if not parse_count(tokens, 2, 2):
        return ([ERR_ARGS], False)
    if not parse_word(tokens[1], 16):
        return ([ERR_ID], False)
    index = store.find(tokens[1])
    if index < 0:
        return ([ERR_NOENT], False)
    return ([describe(store.vehicles[index])], False)


def list_ready(store):
    """Identifiers of vehicles that have not turned a wheel yet."""
    out = []
    for vehicle in store.vehicles:
        if vehicle["status"] == READY:
            out.append(vehicle["vid"])
    return out


def retired_count(store):
    total = 0
    for vehicle in store.vehicles:
        if vehicle["status"] == RETIRED:
            total += 1
    return total
