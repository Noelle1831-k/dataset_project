"""Filtered listing and single-survivor state inspection."""

from parser import parse_id, parse_int, parse_zone, require


def format_state(s):
    """Render one survivor as a stable space separated status line."""
    return "STATE %s %s %d %d %d %d %d %d %d %s" % (
        s.sid, s.char, s.zone, s.hp, s.max_hp, s.stam, s.max_stam,
        s.supply, s.score, s.status())


def cmd_state(world, tokens):
    """Look up a survivor by id and print the full status record."""
    require(tokens, 2)
    sid = parse_id(tokens[1])
    s = world.find(sid)
    return format_state(s)


def matches(s, zone, minimum):
    """Predicate used by the zone scan."""
    if s.zone != zone:
        return False
    if s.score < minimum:
        return False
    return True


def scan_zone(world, zone, minimum):
    """Collect matching survivors and order by score desc then id asc."""
    found = []
    for s in world.survivors:
        if matches(s, zone, minimum):
            found.append(s)
    found.sort(key=lambda item: (-item.score, item.sid))
    return found


def cmd_query(world, tokens):
    """List survivors in a zone whose score reaches a minimum."""
    require(tokens, 3)
    zone = parse_zone(tokens[1])
    minimum = parse_int(tokens[2])
    rows = scan_zone(world, zone, minimum)
    lines = ["QUERY %d" % len(rows)]
    for s in rows:
        lines.append("Q %s %d %d %d" % (s.sid, s.zone, s.hp, s.score))
    return "\n".join(lines)
