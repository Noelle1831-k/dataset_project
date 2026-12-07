"""Line token parsing and validation for the symptom analyzer."""


class ParseError(Exception):
    """A protocol error that maps directly to an ERR output line."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def parse_int(text, low, high):
    """Parse one bounded base-10 integer without floating point."""
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        raise ParseError("ARG")
    if str(value) != text.strip() and not (text.strip().startswith("+") and str(value) == text.strip()[1:]):
        raise ParseError("ARG")
    if value < low or value > high:
        raise ParseError("RANGE")
    return value


def parse_word(text):
    """Accept a compact alphanumeric identifier."""
    if not text or len(text) > 40:
        raise ParseError("ARG")
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            raise ParseError("ARG")
    return text


def parse_csv(text):
    """Split a non-empty comma list into normalized symptom tokens."""
    if not text:
        raise ParseError("EMPTY")
    pieces = text.split(",")
    if len(pieces) > 16:
        raise ParseError("RANGE")
    values = []
    for piece in pieces:
        token = parse_word(piece.strip().lower())
        if token in values:
            continue
        values.append(token)
    if not values:
        raise ParseError("EMPTY")
    return values


def parse_severity(text):
    """Severity is deliberately restricted to the documented 1..5 scale."""
    return parse_int(text, 1, 5)


def parse_cost(text):
    """Costs are non-negative cents, capped to keep arithmetic exact."""
    return parse_int(text, 0, 1000000)


def parse_case_id(text):
    """Patient labels use the same safe token alphabet as condition ids."""
    return parse_word(text)
