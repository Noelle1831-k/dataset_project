"""Line tokenization and typed argument decoding for the frame organizer."""


class ParseError(Exception):
    """A deterministic syntax or argument error."""

    def __init__(self, code: str) -> None:
        super().__init__(code)
        self.code = code


def split_line(line: str) -> list[str]:
    """Split a non-empty input line into whitespace-separated tokens."""
    return line.strip().split()


def read_command(tokens: list[str]) -> str:
    """Validate and normalize the command word."""
    if not tokens:
        raise ParseError("SYNTAX")
    command = tokens[0].lower()
    if not command.isalpha():
        raise ParseError("SYNTAX")
    return command


def read_pairs(tokens: list[str]) -> dict[str, str]:
    """Decode key=value arguments and reject duplicates or malformed keys."""
    pairs: dict[str, str] = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            raise ParseError("SYNTAX")
        key, value = token.split("=")
        key = key.lower()
        if not key or not all(char.isalnum() or char == "_" for char in key) \
                or key in pairs:
            raise ParseError("SYNTAX")
        pairs[key] = value.lower()
    return pairs


def reject_unknown(pairs: dict[str, str], allowed: set[str]) -> None:
    """Reject any key outside the command's accepted schema."""
    for key in pairs:
        if key not in allowed:
            raise ParseError("ARG")


def decode_int(value: str, low: int, high: int) -> int:
    """Decode a bounded base-10 integer without accepting signs or whitespace."""
    if not value or len(value) > 9:
        raise ParseError("ARG")
    if value[0] == "+" or value[0] == "-":
        raise ParseError("ARG")
    if not value.isdigit():
        raise ParseError("ARG")
    number = int(value)
    if number < low or number > high:
        raise ParseError("ARG")
    return number


def decode_token(value: str, maximum: int) -> str:
    """Validate and normalize a short lowercase identifier token."""
    if not value or len(value) > maximum:
        raise ParseError("ARG")
    for char in value:
        if not (char.isalnum() or char == "_" or char == "-"):
            raise ParseError("ARG")
    return value
