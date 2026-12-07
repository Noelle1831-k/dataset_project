"""Line tokenizer plus typed token decoders; pure parsing, no I/O or exceptions."""
from dataclasses import dataclass

MAX_DIGITS = 9
MAX_ID_LEN = 32
MAX_TEAM_LEN = 24
SPORTS = ("SOCCER", "BASKETBALL", "TENNIS", "HOCKEY", "BASEBALL")
ID_CHARS = set("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_")
TEAM_CHARS = ID_CHARS | {"."}


@dataclass(frozen=True)
class CommandLine:
    """Immutable tokenized command: upper-cased verb plus raw argument tokens."""
    verb: str
    args: tuple


def tokenize(raw):
    """Split one input line into a CommandLine, or None when the line is blank."""
    parts = raw.split()
    if not parts:
        return None
    return CommandLine(parts[0].upper(), tuple(parts[1:]))


def parse_int(token):
    """Decode an optional-sign decimal integer, or None when the token is malformed."""
    if not token:
        return None
    body = token[1:] if token[0] in "+-" else token
    if not body or len(body) > MAX_DIGITS or not body.isdigit():
        return None
    sign = -1 if token[0] == "-" else 1
    return sign * int(body)


def bounded_int(token, low, high):
    """Return (value, None) for a bounded integer token, else (0, error_code)."""
    value = parse_int(token)
    if value is None:
        return 0, "SYNTAX"
    if value < low or value > high:
        return 0, "BAD_NUMBER"
    return value, None


def _chars_ok(token, allowed, limit):
    """True when every character is allowed and the length fits the limit."""
    if not token or len(token) > limit:
        return False
    return all(ch in allowed for ch in token)


def valid_id(token):
    """Return True for a well-formed match identifier."""
    return _chars_ok(token, ID_CHARS, MAX_ID_LEN)


def valid_team(token):
    """Return True for a well-formed team or player label."""
    return _chars_ok(token, TEAM_CHARS, MAX_TEAM_LEN)


def decode_sport(token):
    """Normalize a sport name; return (sport, None) or (None, 'UNKNOWN_SPORT')."""
    if not token:
        return None, "UNKNOWN_SPORT"
    sport = token.upper()
    if sport not in SPORTS:
        return None, "UNKNOWN_SPORT"
    return sport, None


def arity_ok(args, expected):
    """Exact argument-count check used by the command router."""
    return len(args) == expected
