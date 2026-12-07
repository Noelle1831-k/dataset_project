"""Line tokenizer and typed argument decoding for the conquest CLI."""

MAX_LINE = 400
MAX_TOKEN = 48
INT_LIMIT = 1_000_000_000


class ParseError(Exception):
    """Raised when a command line cannot be decoded into a command and args."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _is_letter(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def _is_digit(ch):
    return "0" <= ch <= "9"


def _is_key(text):
    if not text:
        return False
    for ch in text:
        if not (_is_letter(ch) or ch == "_"):
            return False
    return True


def parse_int(text):
    """Decode a signed decimal integer token, rejecting any other spelling."""
    if not text or len(text) > 24:
        raise ParseError("SYNTAX")
    body = text[1:] if text[0] == "-" else text
    if not body:
        raise ParseError("SYNTAX")
    for ch in body:
        if not _is_digit(ch):
            raise ParseError("SYNTAX")
    value = int(text)
    if value < -INT_LIMIT or value > INT_LIMIT:
        raise ParseError("RANGE")
    return value


def parse_word(text):
    """Decode a lowercase identifier word used by kind/sort/mode arguments."""
    if not text or len(text) > MAX_TOKEN:
        raise ParseError("SYNTAX")
    for ch in text:
        if not (_is_letter(ch) or _is_digit(ch) or ch == "_"):
            raise ParseError("SYNTAX")
    return text.lower()


def parse_line(line):
    """Return (command, args) for one line, or None when the line is blank."""
    if len(line) > MAX_LINE:
        raise ParseError("SYNTAX")
    parts = line.split()
    if not parts:
        return None
    command = parts[0].upper()
    for ch in command:
        if not _is_letter(ch):
            raise ParseError("SYNTAX")
    args = {}
    for token in parts[1:]:
        if len(token) > MAX_TOKEN or token.count("=") != 1:
            raise ParseError("SYNTAX")
        key, raw = token.split("=")
        key = key.lower()
        if not _is_key(key) or not raw:
            raise ParseError("SYNTAX")
        if key in args:
            raise ParseError("ARG")
        args[key] = raw
    return command, args
