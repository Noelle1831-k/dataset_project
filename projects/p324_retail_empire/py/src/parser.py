"""Tokenization and integer parsing for the Retail Empire protocol."""

ALLOWED_COMMANDS = (
    "INIT", "ADD", "PRICE", "BUY", "MARKET",
    "STEP", "UNDO", "RANK", "STATS", "QUIT",
)

MAX_MONEY = 1000000000
MAX_PRICE = 10000000
MAX_UNITS = 1000000


class ParseError(Exception):
    """Raised when a request cannot be interpreted."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    parts = line.strip().split()
    if not parts:
        return []
    return parts


def parse_int(token, low, high, code):
    text = token.strip()
    if not text:
        raise ParseError(code)
    sign = 1
    if text[0] == "-":
        sign = -1
        text = text[1:]
    elif text[0] == "+":
        text = text[1:]
    if not text:
        raise ParseError("ERR INT")
    for ch in text:
        if ch < "0" or ch > "9":
            raise ParseError("ERR INT")
    value = 0
    for ch in text:
        value = value * 10 + (ord(ch) - 48)
    value = sign * value
    if value < low or value > high:
        raise ParseError(code)
    return value


def parse_word(token, max_len):
    text = token.strip()
    if not text or len(text) > max_len:
        raise ParseError("ERR ARGS")
    for ch in text:
        if ch.isspace() or ch == "|" or ch == ",":
            raise ParseError("ERR ARGS")
    return text


def expect_args(tokens, count):
    if len(tokens) != count:
        raise ParseError("ERR ARGS")


def parse_command(tokens):
    verb = tokens[0].upper()
    if verb not in ALLOWED_COMMANDS:
        raise ParseError("ERR UNKNOWN")
    return verb, tokens[1:]
