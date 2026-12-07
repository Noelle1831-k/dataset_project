"""Token, identifier, and bounded integer parsing helpers."""

MAX_TOKEN = 24
MAX_MONEY = 1000000000
_ALPHA = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ"
_DIGITS = "0123456789"
_PUNCT = "_-."


class InputError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    text = line.strip()
    if not text:
        return []
    return text.split()


def is_identifier(value):
    if not value or len(value) > MAX_TOKEN:
        return False
    for ch in value:
        if ch not in _ALPHA and ch not in _DIGITS and ch not in _PUNCT:
            return False
    return True


def require_identifier(value):
    if not is_identifier(value):
        raise InputError("ARG")
    return value


def parse_int(value, low, high):
    if not value:
        raise InputError("ARG")
    index = 0
    if value[0] == "-":
        index = 1
    if index == len(value):
        raise InputError("ARG")
    while index < len(value):
        if value[index] not in _DIGITS:
            raise InputError("ARG")
        index += 1
    try:
        number = int(value)
    except ValueError:
        raise InputError("ARG")
    if number < low or number > high:
        raise InputError("ARG")
    return number


def require_arity(tokens, count):
    if len(tokens) != count:
        raise InputError("SYNTAX")


def decode_command(line):
    tokens = tokenize(line)
    if not tokens:
        return None
    command = tokens[0].upper()
    if not is_identifier(command):
        raise InputError("SYNTAX")
    return command, tokens[1:]
