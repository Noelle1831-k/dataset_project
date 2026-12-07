"""Line tokenizer, strict integer decoding and argument validation helpers."""

MAX_ARG_VALUE = 1000000000
MAX_DIGITS = 9


class TokenError(Exception):
    """Raised when a command line cannot be decoded into a verb and arguments."""


def split_tokens(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def decode_int(raw):
    """Decode one strict decimal integer, rejecting signs other than '-'."""
    text = raw.strip()
    if not text:
        raise TokenError("EMPTY_NUMBER")
    body = text[1:] if text[0] == "-" else text
    if not body or len(body) > MAX_DIGITS:
        raise TokenError("NUMBER_LENGTH")
    for ch in body:
        if ch < "0" or ch > "9":
            raise TokenError("NUMBER_DIGITS")
    value = int(text)
    if value < -MAX_ARG_VALUE or value > MAX_ARG_VALUE:
        raise TokenError("NUMBER_RANGE")
    return value


def decode_pairs(tokens):
    """Decode `key=value` tokens into a dict, refusing duplicates and junk."""
    pairs = {}
    for token in tokens:
        if "=" not in token:
            raise TokenError("MISSING_EQUALS")
        key, _, raw = token.partition("=")
        if not key or key in pairs:
            raise TokenError("BAD_KEY")
        if not key.isalpha() or not key.islower():
            raise TokenError("BAD_KEY")
        pairs[key] = raw
    return pairs


def parse_command(line):
    """Return `(verb, pairs, error_code)`; error_code is None on success."""
    tokens = split_tokens(line)
    if not tokens:
        return None, {}, "EMPTY"
    verb = tokens[0]
    try:
        pairs = decode_pairs(tokens[1:])
    except TokenError:
        return verb, {}, "SYNTAX"
    if not verb.isalpha() or not verb.isupper():
        return None, {}, "SYNTAX"
    return verb, pairs, None


def int_arg(pairs, key, default=None, required=True):
    """Return `(value, error_code)` for an integer argument."""
    if key not in pairs:
        if required:
            return None, "BAD_ARG"
        return default, None
    try:
        return decode_int(pairs[key]), None
    except TokenError:
        return None, "BAD_VALUE"


def word_arg(pairs, key, max_len=16):
    """Return `(word, error_code)` for a lowercase ASCII identifier argument."""
    if key not in pairs:
        return None, "BAD_ARG"
    raw = pairs[key]
    if not raw or len(raw) > max_len:
        return None, "BAD_VALUE"
    for ch in raw:
        if ch < "a" or ch > "z":
            return None, "BAD_VALUE"
    return raw, None
