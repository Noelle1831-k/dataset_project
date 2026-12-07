"""Line tokenizer and strict scalar decoders for TeamBuilderX."""

SPORTS = ("basketball", "football", "baseball", "hockey")
ROLES = (
    "guard", "forward", "center", "pitcher", "catcher",
    "goalie", "defender", "striker", "winger", "quarterback",
)


class InputError(Exception):
    """Raised when a command token violates syntax or numeric bounds."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a raw protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(text, low, high):
    """Decode one signed decimal token and enforce an inclusive range."""
    if not text:
        raise InputError("BAD_TYPE")
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        raise InputError("BAD_TYPE")
    value = int(text, 10)
    if value < low or value > high:
        raise InputError("RANGE")
    return value


def parse_word(text, low, high):
    """Validate a compact ASCII word token and its length."""
    if not text or not text.isascii() or not text.isalnum():
        raise InputError("BAD_TYPE")
    if len(text) < low or len(text) > high:
        raise InputError("RANGE")
    return text


def require_sport(text):
    """Return a canonical sport token or raise a domain-facing error."""
    if text not in SPORTS:
        raise InputError("UNKNOWN")
    return text


def require_role(text):
    """Return a canonical role token or raise a domain-facing error."""
    if text not in ROLES:
        raise InputError("UNKNOWN")
    return text
