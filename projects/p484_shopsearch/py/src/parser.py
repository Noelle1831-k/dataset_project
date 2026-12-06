"""Token scanning and strict integer validation for the ShopSearch protocol."""

MAX_PRICE = 100000000
MAX_STOCK = 1000000
MAX_RATING = 10000
MAX_STARS = 5


def split_tokens(line):
    """Whitespace tokenizer; the protocol has no quoting."""
    return [tok for tok in line.split() if tok != ""]


def parse_int(text):
    """Strict decimal parse. Returns (value, ok); no '+' sign, no junk suffix."""
    if not text:
        return 0, False
    index = 0
    if text[0] == "-":
        index = 1
        if len(text) == 1:
            return 0, False
    for pos in range(index, len(text)):
        if text[pos] < "0" or text[pos] > "9":
            return 0, False
    value = int(text)
    if value < -2147483648 or value > 2147483647:
        return 0, False
    return value, True


def parse_bounded(text, low, high):
    """Parse an integer inside an inclusive range. Returns (value, error_code)."""
    value, ok = parse_int(text)
    if not ok:
        return 0, "ERR PARSE"
    if value < low or value > high:
        return 0, "ERR RANGE"
    return value, None


def parse_stars(text):
    """Review stars are a tight 1..5 integer domain."""
    value, ok = parse_int(text)
    if not ok:
        return 0, "ERR PARSE"
    if value < 1 or value > MAX_STARS:
        return 0, "ERR RANGE"
    return value, None


def require_arity(tokens, count):
    """A command line must carry exactly `count` tokens (command included)."""
    if len(tokens) != count:
        return False
    for tok in tokens:
        if tok == "":
            return False
    return True
