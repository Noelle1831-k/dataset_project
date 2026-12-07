"""Tokenization and strict primitive parsers for the trainer protocol."""

SPECIES = ("dragon", "unicorn", "phoenix")
SKILLS = ("fly", "race", "battle")
MODES = ("fly", "race", "battle")


def tokenize(line):
    return line.strip().split()


def _ascii_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def _ascii_digit(ch):
    return "0" <= ch <= "9"


def parse_id(token):
    if token is None or len(token) < 1 or len(token) > 16:
        return None
    for ch in token:
        if not (_ascii_alpha(ch) or _ascii_digit(ch) or ch == "_"):
            return None
    return token


def parse_int(token, low, high):
    if token is None or token == "":
        return None
    start = 1 if token[0] == "-" else 0
    if start == len(token):
        return None
    for i in range(start, len(token)):
        if not _ascii_digit(token[i]):
            return None
    value = int(token)
    if value < low or value > high:
        return None
    return value


def parse_species(token, allow_all=False):
    if allow_all and token == "all":
        return "all"
    for name in SPECIES:
        if token == name:
            return name
    return None


def parse_skill(token):
    for name in SKILLS:
        if token == name:
            return name
    return None


def command_name(token):
    if token is None:
        return None
    return token.upper()
