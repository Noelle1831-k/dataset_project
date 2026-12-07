MAX_TOKEN = 32
INT_CAP = 1000000000000


def split_fields(line):
    """Whitespace tokeniser; blank lines yield an empty field list."""
    return line.split()


def upper(token):
    """ASCII-only upper-casing so every runtime folds identically."""
    out = []
    for ch in token:
        if "a" <= ch <= "z":
            out.append(chr(ord(ch) - 32))
        else:
            out.append(ch)
    return "".join(out)


def is_digit(ch):
    return "0" <= ch <= "9"


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def parse_int(tok):
    """Strict signed-integer parser; returns None on any malformed token."""
    if tok is None or tok == "":
        return None
    idx = 0
    sign = 1
    if tok[0] == "-" or tok[0] == "+":
        if tok[0] == "-":
            sign = -1
        idx = 1
    if idx >= len(tok):
        return None
    value = 0
    while idx < len(tok):
        ch = tok[idx]
        if not is_digit(ch):
            return None
        value = value * 10 + (ord(ch) - 48)
        if value > INT_CAP:
            return None
        idx += 1
    return sign * value


def valid_token(tok):
    """Identifiers are 1..32 chars of ASCII alphanumerics, '_' or '-'."""
    if tok is None:
        return False
    if len(tok) < 1 or len(tok) > MAX_TOKEN:
        return False
    for ch in tok:
        if is_alpha(ch) or is_digit(ch):
            continue
        if ch == "_" or ch == "-":
            continue
        return False
    return True


def in_range(value, low, high):
    return value is not None and value >= low and value <= high


def arg_count(fields, expected):
    return len(fields) == expected


def err(code):
    return "ERR " + code


def to_int(tok):
    """Parse or report ERR ARG so callers stay branch-light."""
    value = parse_int(tok)
    if value is None:
        return None, err("ARG")
    return value, None
