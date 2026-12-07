"""Line tokenizer and typed argument decoder for TeamRecruiter."""
import re

_IDENTIFIER_RE = re.compile(r"^[A-Za-z0-9_.-]+$")
_INTEGER_RE = re.compile(r"^[+-]?[0-9]+$")
MAX_TOKEN = 32


def tokenize(line):
    """Split a stripped protocol line on ASCII whitespace."""
    return line.strip().split()


def parse_pairs(tokens):
    """Decode command arguments of the form key=value into a dictionary."""
    pairs = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            return None, "ERR SYNTAX"
        key, value = token.split("=", 1)
        if not key or not value:
            return None, "ERR SYNTAX"
        if key in pairs:
            return None, "ERR SYNTAX"
        pairs[key] = value
    return pairs, None


def parse_int(text):
    """Decode a strict base-10 integer, rejecting signs in odd places."""
    if not _INTEGER_RE.fullmatch(text):
        return None
    try:
        return int(text)
    except ValueError:
        return None


def decode_int(value, low, high, key, pairs):
    """Decode and bounds-check one required integer argument."""
    if key not in pairs:
        return None, "ERR MISSING_ARG"
    number = parse_int(pairs[key])
    if number is None:
        return None, "ERR TYPE"
    if number < low or number > high:
        return None, "ERR RANGE"
    return number, None


def decode_optional_int(pairs, key, low, high, fallback):
    """Decode an optional bounded integer or return its protocol default."""
    if key not in pairs:
        return fallback, None
    return decode_int(pairs[key], low, high, key, pairs)


def identifier_ok(text):
    """Accept compact ASCII tokens to guarantee cross-language lexicographic parity."""
    return bool(text) and len(text) <= MAX_TOKEN and _IDENTIFIER_RE.fullmatch(text) is not None


def reject_unknown(pairs, allowed):
    """Reject any argument key outside a command's declared vocabulary."""
    for key in pairs:
        if key not in allowed:
            return "ERR UNKNOWN_ARG"
    return None


def has_only_keys(pairs, keys):
    """Require the exact set of keys for fully mandatory command forms."""
    if set(pairs.keys()) != set(keys):
        if any(key not in pairs for key in keys):
            return "ERR MISSING_ARG"
        return "ERR UNKNOWN_ARG"
    return None


def parse_request(line):
    """Return (command, argument map, diagnostic) for one raw line."""
    tokens = tokenize(line)
    if not tokens:
        return None, None, None
    command = tokens[0].upper()
    pairs, error = parse_pairs(tokens)
    if error is not None:
        return command, None, error
    return command, pairs, None
