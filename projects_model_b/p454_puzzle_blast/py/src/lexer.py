"""Line tokenizer and strict integer decoders for the Puzzle Blast protocol."""


class ParseError(Exception):
    """A lexical or numeric protocol error carrying a stable error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Return uppercase command tokens for a non-empty input line."""
    stripped = line.strip()
    if not stripped:
        return []
    return [part.upper() for part in stripped.split()]


def decode_int(text):
    """Decode an optionally signed decimal integer without tabs or spaces."""
    if not text:
        raise ParseError("ERR ARGS")
    body = text[1:] if text[:1] in ("+", "-") else text
    if not body.isdigit():
        raise ParseError("ERR ARGS")
    try:
        return int(text, 10)
    except ValueError as exc:
        raise ParseError("ERR ARGS") from exc


def require_range(value, low, high):
    """Validate an inclusive integer range and return it unchanged."""
    if value < low or value > high:
        raise ParseError("ERR BOUNDS")
    return value


def parse_exact(tokens, count, low, high):
    """Parse exactly count bounded integers from the tail of a token list."""
    if len(tokens) != count + 1:
        raise ParseError("ERR ARGS")
    values = [decode_int(item) for item in tokens[1:]]
    for value in values:
        require_range(value, low, high)
    return values


def parse_query_args(tokens):
    """Parse the small QUERY sub-language into a canonical tuple."""
    if len(tokens) < 2:
        raise ParseError("ERR ARGS")
    mode = tokens[1]
    if mode == "FILTER" and len(tokens) == 3:
        return ("FILTER", decode_int(tokens[2]))
    if mode == "CELL" and len(tokens) == 4:
        return ("CELL", decode_int(tokens[2]), decode_int(tokens[3]))
    if mode == "RANK" and len(tokens) == 3:
        return ("RANK", decode_int(tokens[2]))
    raise ParseError("ERR ARGS")
