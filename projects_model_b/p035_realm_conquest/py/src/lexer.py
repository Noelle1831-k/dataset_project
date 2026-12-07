"""Line tokenization and scalar validation for Realm Conquest."""

MAX_INT = 1000000
TERRAINS = ("plain", "forest", "hills", "marsh")
SORTS = ("id", "troops", "terrain", "realm")
STATUSES = ("home", "destroyed")


def tokenize(line):
    """Split one transport line, or return an empty list for blank input."""
    return line.strip().split()


def parse_pairs(parts):
    """Decode whitespace-separated key=value tokens with duplicate checks."""
    args = {}
    for token in parts:
        if token.count("=") != 1:
            return None
        key, value = token.split("=", 1)
        if not key or not value or key in args:
            return None
        args[key] = value
    return args


def parse_int(value):
    """Accept only unsigned decimal ASCII within the shared integer bound."""
    if not value or len(value) > 9 or not value.isdigit():
        return None
    number = int(value, 10)
    if number > MAX_INT:
        return None
    return number


def parse_name(value):
    """Validate realm and army identifiers without locale-sensitive rules."""
    if not value or len(value) > 16:
        return None
    first = value[0]
    if not (first.isascii() and (first.islower() or first.isdigit())):
        return None
    for char in value[1:]:
        if not char.isascii() or not (char.islower() or char.isdigit()
                                      or char in "_-"):
            return None
    return value


def parse_terrain(value):
    """Return a canonical terrain token or None."""
    return value if value in TERRAINS else None


def parse_sort(value):
    """Return a canonical sort key or None."""
    return value if value in SORTS else None


def parse_status(value):
    """Return a canonical army status token or None."""
    return value if value in STATUSES else None


def accepts(args, allowed, required):
    """Check exact argument keys and report missing or unknown keys."""
    keys = set(args)
    if not set(required).issubset(keys):
        return False
    if not keys.issubset(set(allowed)):
        return False
    return True
