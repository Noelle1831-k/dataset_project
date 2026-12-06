"""Tokenizing and validation helpers for the graphics editor line protocol."""

MAX_DIM = 4096
MAX_ID = 16
MAX_TOKEN = 12


def tokenize(line):
    """Split a raw line into command tokens, dropping comments and blanks."""
    cut = line.find("#")
    if cut >= 0:
        line = line[:cut]
    line = line.strip()
    if line == "":
        return []
    return line.split()


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_digit(ch):
    return "0" <= ch <= "9"


def valid_id(tok):
    """Identifiers are 1..16 chars of letters, digits and underscores."""
    if tok is None or tok == "" or len(tok) > MAX_ID:
        return False
    for ch in tok:
        if not (is_alpha(ch) or is_digit(ch) or ch == "_"):
            return False
    return True


def valid_token(tok):
    """Free-form tags and shape names: 1..12 chars, no dash marker, no spaces."""
    if tok is None or tok == "" or tok == "-" or len(tok) > MAX_TOKEN:
        return False
    for ch in tok:
        if ch == "#" or ch.isspace():
            return False
    return True


def parse_int(tok):
    """Strict signed decimal parse. Returns None when the token is not an int."""
    if tok is None or tok == "":
        return None
    start = 0
    if tok[0] == "+" or tok[0] == "-":
        if len(tok) == 1:
            return None
        start = 1
    for i in range(start, len(tok)):
        if not is_digit(tok[i]):
            return None
    try:
        return int(tok)
    except ValueError:
        return None


def parse_range(tok, lo, hi):
    """Parse tok and require lo <= value <= hi, else None."""
    val = parse_int(tok)
    if val is None:
        return None
    if val < lo or val > hi:
        return None
    return val


def parse_args(parts, count):
    """Ensure the token list has exactly count operands after the verb."""
    if len(parts) != count + 1:
        return False
    return True


def split_row(parts, count):
    """Return (ok, args) for a fixed-arity command row."""
    if not parse_args(parts, count):
        return False, []
    return True, parts[1:]
