"""Line tokenizer and typed token decoders for the travel protocol."""
from domain import AppError

COMMANDS = (
    "REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
    "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT",
)
FILTER_KEYS = ("mode", "min_days", "max_days", "min_score", "sort", "order", "limit")
SORT_KEYS = ("id", "days", "budget", "score")
ORDERS = ("asc", "desc")


def split_line(line):
    """Return whitespace-separated tokens for one input line."""
    return line.strip().split()


def command_of(tokens):
    """Return the validated uppercase command name."""
    if not tokens:
        raise AppError("CMD")
    name = tokens[0]
    if name not in COMMANDS:
        raise AppError("CMD")
    return name


def parse_pairs(tokens, allowed):
    """Decode key=value tokens, rejecting unknown, empty or duplicate keys."""
    pairs = {}
    for token in tokens[1:]:
        if "=" not in token:
            raise AppError("SYNTAX")
        key, _, value = token.partition("=")
        if key not in allowed or value == "" or key in pairs:
            raise AppError("ARG")
        pairs[key] = value
    return pairs


def decode_int(text, low, high, code="RANGE"):
    """Decode an optionally signed decimal integer inside [low, high]."""
    if not text:
        raise AppError("TYPE")
    body = text[1:] if text[0] == "-" else text
    if not body.isdigit():
        raise AppError("TYPE")
    value = int(text)
    if value < low or value > high:
        raise AppError(code)
    return value


def decode_word(text, low, high):
    """Decode an alphanumeric identifier token within a length range."""
    if len(text) < low or len(text) > high:
        raise AppError("RANGE")
    for char in text:
        if not (char.isalnum() or char in "_-"):
            raise AppError("TYPE")
    return text


def decode_choice(text, choices):
    if text not in choices:
        raise AppError("ARG")
    return text


def require(pairs, key):
    if key not in pairs:
        raise AppError("ARG")
    return pairs[key]
