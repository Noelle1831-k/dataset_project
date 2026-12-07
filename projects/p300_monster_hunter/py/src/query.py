"""Query filtering, zone scans and deterministic triple-key ordering."""

from parser import err, in_range, parse_args
from store import STATUS_ACTIVE, STATUS_HUNTED


def active_matches(world, zone, min_threat):
    """Collect active monsters matching the zone and threat filters."""
    picked = []
    for mon in world.roster:
        if mon["status"] != STATUS_ACTIVE:
            continue
        if zone != 0 and mon["zone"] != zone:
            continue
        if mon["threat"] < min_threat:
            continue
        picked.append(dict(mon))
    return picked


def sort_query_rows(rows):
    """Threat desc, then hp asc, then id asc for stable tie-breaking."""
    ordered = sorted(rows, key=lambda mon: (-mon["threat"], mon["hp"], mon["id"]))
    return ordered


def handle_query(world, tokens):
    args = parse_args(tokens, 2)
    if args is None:
        return err("ARGS")

    zone, min_threat = args
    if not in_range(zone, 0, 9):
        return err("RANGE")
    if not in_range(min_threat, 0, 5):
        return err("RANGE")

    rows = sort_query_rows(active_matches(world, zone, min_threat))
    lines = ["COUNT %d" % len(rows)]
    for mon in rows:
        lines.append(
            "M %d %d %d %d %d"
            % (mon["id"], mon["zone"], mon["threat"], mon["hp"], mon["reward"])
        )
    return lines


def hunted_roster(world):
    """Hunted monsters survive in the roster for ranking queries."""
    picked = []
    for mon in world.roster:
        if mon["status"] == STATUS_HUNTED:
            picked.append(mon)
    return picked
