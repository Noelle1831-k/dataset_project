"""Predicate filtering, range scanning and prestige leaderboards."""
from lexer import ArgError, parse_choice, parse_int, require_args

FILTER_KEYS = ("POWER", "GOLD", "WOOD", "STONE", "TROOPS", "WALLS", "RAIDS")
FILTER_OPS = ("LT", "LE", "EQ", "GE", "GT")
MAX_RANK = 50


def metric_value(kingdom, key):
    """Project one kingdom onto the numeric field named by a filter key."""
    if key == "POWER":
        return kingdom.power()
    if key == "TROOPS":
        return kingdom.total_troops()
    if key == "WALLS":
        return kingdom.walls
    if key == "RAIDS":
        return kingdom.raids_won
    return getattr(kingdom, key.lower())


def matches(value, op, target):
    """Evaluate one comparison operator against an integer target."""
    if op == "LT":
        return value < target
    if op == "LE":
        return value <= target
    if op == "EQ":
        return value == target
    if op == "GE":
        return value >= target
    return value > target


def select(kingdoms, key, op, target):
    """Filter kingdoms and order survivors by value desc, then name asc."""
    rows = []
    for kingdom in kingdoms:
        value = metric_value(kingdom, key)
        if matches(value, op, target):
            rows.append((kingdom, value))
    rows.sort(key=lambda row: (-row[1], row[0].name))
    return rows


def parse_filter(tokens):
    """Decode the three FILTER arguments and return a validated tuple."""
    require_args(tokens, 3)
    key = parse_choice(tokens[0], FILTER_KEYS, "KEY")
    op = parse_choice(tokens[1], FILTER_OPS, "OP")
    target = parse_int(tokens[2], 0, 999999)
    return key, op, target


def filter_lines(kingdoms, tokens):
    """Render the filtered projection block for a REPORT FILTER request."""
    key, op, target = parse_filter(tokens)
    rows = select(kingdoms, key, op, target)
    lines = ["ROW {0} {1}={2}".format(kingdom.name, key, value) for kingdom, value in rows]
    lines.append("END FILTER count={0} key={1} op={2} value={3}".format(len(rows), key, op, target))
    return lines


def rank_order(kingdoms):
    """Return kingdoms sorted by prestige descending with a name tie-break."""
    return sorted(kingdoms, key=lambda kingdom: (-kingdom.power(), kingdom.name))


def leaderboard_lines(kingdoms, limit):
    """Render the top-K prestige table for a REPORT LEADERBOARD request."""
    if limit < 1 or limit > MAX_RANK:
        raise ArgError("RANGE")
    ranked = rank_order(kingdoms)
    taken = ranked[:limit]
    lines = [
        "RANK {0} {1} power={2} troops={3}".format(index + 1, kingdom.name, kingdom.power(), kingdom.total_troops())
        for index, kingdom in enumerate(taken)
    ]
    lines.append("END LEADERBOARD count={0}".format(len(taken)))
    return lines
