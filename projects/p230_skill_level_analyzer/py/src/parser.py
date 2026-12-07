"""Token and integer parsing helpers shared by the skill analyzer."""

TIERS = ("NOVICE", "INTERMEDIATE", "ADVANCED", "EXPERT", "MASTER")
MAX_ID = 2000000000
MAX_NAME = 31


class CommandError(Exception):
    """A recoverable protocol error that carries a stable output code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_line(line):
    """Split one input line into whitespace-delimited tokens."""
    return line.split()


def parse_int(text):
    """Parse a signed decimal integer with no surrounding characters."""
    if not text:
        raise CommandError("ERR ARG")
    index = 0
    if text[0] in "+-":
        index = 1
    if index >= len(text) or not text[index:].isdigit():
        raise CommandError("ERR ARG")
    value = int(text)
    if value < -MAX_ID or value > MAX_ID:
        raise CommandError("ERR RANGE")
    return value


def parse_positive(text):
    """Parse an identifier constrained to the positive protocol range."""
    value = parse_int(text)
    if value <= 0 or value > MAX_ID:
        raise CommandError("ERR ARG")
    return value


def parse_bounded(text, low, high):
    """Parse an integer in an inclusive range."""
    value = parse_int(text)
    if value < low or value > high:
        raise CommandError("ERR RANGE")
    return value


def parse_name(text):
    """Validate a single-token skill name."""
    if not text or len(text) > MAX_NAME:
        raise CommandError("ERR ARG")
    return text


def parse_tier(text):
    """Return ALL or one canonical tier name."""
    upper = text.upper()
    if upper == "ALL" or upper in TIERS:
        return upper
    raise CommandError("ERR ARG")


def tier_name(index):
    """Map a non-negative tier index to a canonical label."""
    if index < 0 or index >= len(TIERS):
        return TIERS[0]
    return TIERS[index]
