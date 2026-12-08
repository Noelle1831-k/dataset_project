"""Strict token decoding for the line protocol."""

ARCHETYPES = ("RUSH", "CONTROL", "ECON", "HYBRID")
ACTIONS = ("CLAIM", "BUILD", "STRIKE", "ADAPT")
FILTER_KEYS = ("archetype", "min_score", "sort", "limit")


class LexError(Exception):
    """A recoverable protocol error carrying a stable code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    return line.split()


def parse_int(token, low, high):
    if not token.isdigit():
        raise LexError("TYPE")
    value = int(token, 10)
    if value < low or value > high:
        raise LexError("RANGE")
    return value


def parse_ident(token):
    if not token or len(token) > 16:
        raise LexError("ID")
    if not token[0].isalnum():
        raise LexError("ID")
    for ch in token:
        if not (ch.isalnum() or ch in "_-"):
            raise LexError("ID")
    return token


def parse_archetype(token):
    if token not in ARCHETYPES:
        raise LexError("ARG")
    return token


def parse_action(token):
    if token not in ACTIONS:
        raise LexError("ARG")
    return token


def parse_filter_args(tokens):
    spec = {"archetype": None, "min_score": 0, "sort": "score", "limit": 5}
    seen = set()
    for token in tokens:
        if token.count("=") != 1:
            raise LexError("SYNTAX")
        key, raw = token.split("=")
        if key not in FILTER_KEYS or key in seen or raw == "":
            raise LexError("SYNTAX")
        seen.add(key)
        if key == "archetype":
            spec[key] = parse_archetype(raw)
        elif key == "min_score":
            spec[key] = parse_int(raw, 0, 100000)
        elif key == "limit":
            spec[key] = parse_int(raw, 1, 50)
        elif raw not in ("score", "id"):
            raise LexError("ARG")
        else:
            spec[key] = raw
    return spec
