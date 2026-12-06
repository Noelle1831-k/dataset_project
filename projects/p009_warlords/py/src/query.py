"""Filtering and presentation for province list queries."""

import parser
import ranking
import store


def filter_provinces(world, owner=None, terrain=None):
    """Select matching provinces and return them ordered by ascending id."""
    rows = []
    for province in world["provinces"]:
        if owner is not None and province["owner"] != owner:
            continue
        if terrain is not None and province["terrain"] != terrain:
            continue
        rows.append(province)
    rows.sort(key=lambda province: province["id"])
    return rows


def format_province(province):
    """Render one canonical PROV output row."""
    return "PROV %d %s %s %s %d %d %d" % (
        province["id"], province["name"], province["owner"],
        province["terrain"], province["troops"], province["gold"],
        ranking.score(province))


def query_command(world, tokens):
    """Validate QUERY arguments and return its ordered output lines."""
    if len(tokens) < 2 or len(tokens) > 3:
        return False, ["ERR ARGS"]
    owner = tokens[1]
    if not parser.is_ident(owner):
        return False, ["ERR OWNER"]
    terrain = None
    if len(tokens) == 3:
        terrain = tokens[2]
        if not parser.is_terrain(terrain):
            return False, ["ERR TERRAIN"]
    rows = filter_provinces(world, owner, terrain)
    lines = []
    for province in rows:
        lines.append(format_province(province))
    lines.append("COUNT %d" % len(rows))
    return True, lines


def count_by_owner(world, owner):
    """Return a compact ownership count useful to analytics callers."""
    total = 0
    for province in world["provinces"]:
        if province["owner"] == owner:
            total += 1
    return total


def strongest_owned(world, owner):
    """Return the highest scoring province for owner, or None."""
    rows = filter_provinces(world, owner, None)
    best = None
    for province in rows:
        if best is None or ranking.score(province) > ranking.score(best):
            best = province
    return best
