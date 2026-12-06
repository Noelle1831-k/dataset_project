"""Line tokenizer and primitive validators for the data explorer CLI."""

MAX_COLS = 8
MAX_NAME = 15
INT_LIMIT = 1000000000

ERR_SYNTAX = "SYNTAX"
ERR_BAD_NAME = "BAD_NAME"
ERR_DUP_COL = "DUP_COL"
ERR_ARITY = "ARITY"
ERR_TOO_MANY = "TOO_MANY_COLS"
ERR_BAD_INT = "BAD_INT"
ERR_BAD_OP = "BAD_OP"
ERR_BAD_ARG = "BAD_ARG"
ERR_BAD_AGG = "BAD_AGG"
ERR_TABLE_LIMIT = "TABLE_LIMIT"
ERR_NO_TABLE = "NO_TABLE"
ERR_TABLE_EXISTS = "TABLE_EXISTS"
ERR_NO_ROW = "NO_ROW"
ERR_ROW_EXISTS = "ROW_EXISTS"
ERR_NO_COL = "NO_COL"
ERR_NO_HISTORY = "NO_HISTORY"
ERR_UNKNOWN_CMD = "UNKNOWN_CMD"


def fail(code):
    print("ERR " + code)


def split_line(line):
    """Tokenize a raw input line into whitespace separated fields."""
    tokens = []
    for chunk in line.strip().split():
        if chunk:
            tokens.append(chunk)
    return tokens


def is_ascii_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_ascii_digit(ch):
    return "0" <= ch <= "9"


def valid_name(tok):
    """Table and column names are 1..15 ascii alnum/underscore fields."""
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > MAX_NAME:
        return False
    for ch in tok:
        if not (is_ascii_alpha(ch) or is_ascii_digit(ch) or ch == "_"):
            return False
    return True


def parse_int(tok):
    """Strict signed base-10 integer parse, None if malformed or out of range."""
    if tok is None or len(tok) == 0:
        return None
    body = tok
    if tok[0] == "+" or tok[0] == "-":
        body = tok[1:]
    if len(body) == 0:
        return None
    for ch in body:
        if not is_ascii_digit(ch):
            return None
    value = int(tok)
    if value < -INT_LIMIT or value > INT_LIMIT:
        return None
    return value


def parse_cols(tok):
    """Return (names, error_code); error_code is None on success."""
    raw = tok.split(",")
    if len(raw) > MAX_COLS:
        return None, ERR_TOO_MANY
    names = []
    for part in raw:
        if not valid_name(part):
            return None, ERR_BAD_NAME
        for seen in names:
            if seen == part:
                return None, ERR_DUP_COL
        names.append(part)
    return names, None


def parse_limit(tok):
    value = parse_int(tok)
    if value is None or value < 0:
        return None
    return value
