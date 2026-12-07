"""Line tokenizer and lexical validators for the verb protocol."""


class LexError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def split_command(line):
    """Split a non-blank line into an upper-case verb and a token map."""
    text = line.strip()
    if not text or len(text) > 512 or not text.isascii():
        raise LexError("SYNTAX")
    parts = text.split()
    command = parts[0].upper()
    pairs = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, value = token.split("=")
        if not key or not value or key in pairs:
            raise LexError("SYNTAX")
        pairs[key] = value
    return command, pairs


def require(pairs, names):
    """Require exactly the named keys."""
    if set(pairs) != set(names):
        raise LexError("ARG")


def parse_int(pairs, key, low, high):
    """Parse a bounded base-10 integer."""
    raw = pairs.get(key)
    if raw is None or raw.startswith("+") or not raw.lstrip("-").isdigit():
        raise LexError("ARG")
    try:
        value = int(raw, 10)
    except ValueError:
        raise LexError("ARG")
    if value < low or value > high:
        raise LexError("ARG")
    return value


def valid_id(value):
    """Identifiers are short ASCII alphanumeric strings."""
    return 1 <= len(value) <= 12 and value.isascii() and value.isalnum()


def valid_word(value, minimum=2):
    """Verb lemmas and stems are lowercase ASCII words."""
    return minimum <= len(value) <= 20 and value.isascii() and value.isalpha() and value.islower()


def valid_choice(value, choices):
    """Validate membership without surprising coercion."""
    return value in choices
