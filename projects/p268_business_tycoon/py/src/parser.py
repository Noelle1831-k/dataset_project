"""Line tokenizer plus strict integer / identifier validation helpers."""

MAX_NAME = 24
MAX_SKU = 12
INT_LIMIT = 1000000000000000


class Err(Exception):
    """Carries a stable error code that maps directly to `ERR <CODE>` output."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def tokens(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.split()


def to_int(tok):
    """Parse an optionally signed decimal integer without any float detour."""
    if tok is None or tok == "":
        raise Err("ARG")
    sign = 1
    i = 0
    if tok[0] == "-":
        sign = -1
        i = 1
    elif tok[0] == "+":
        i = 1
    if i >= len(tok):
        raise Err("ARG")
    total = 0
    while i < len(tok):
        ch = tok[i]
        if ch < "0" or ch > "9":
            raise Err("ARG")
        total = total * 10 + (ord(ch) - 48)
        if total > INT_LIMIT:
            raise Err("ARG")
        i += 1
    return sign * total


def is_word(tok, upper=False):
    """Identifiers are short alphanumeric words (SKUs may be upper-case only)."""
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > MAX_SKU:
        return False
    for ch in tok:
        if upper:
            if not (("A" <= ch <= "Z") or ("0" <= ch <= "9") or ch == "_"):
                return False
        elif not (ch.isalnum() or ch == "_"):
            return False
    return True


def need(toks, count):
    """Enforce an exact token count, counting the command word itself."""
    if len(toks) != count:
        raise Err("SYNTAX")


def arg_int(toks, index):
    """Fetch and convert the argument at `index`, guarding the arity first."""
    if index >= len(toks):
        raise Err("SYNTAX")
    return to_int(toks[index])


def in_range(value, lo, hi):
    """Domain check that raises the canonical DOMAIN error."""
    if value < lo or value > hi:
        raise Err("DOMAIN")
    return value


def name_arg(tok):
    """Validate an employee name and return it unchanged."""
    if tok is None or len(tok) > MAX_NAME:
        raise Err("ARG")
    if not is_word(tok):
        raise Err("ARG")
    return tok


def sku_arg(tok):
    """Validate an upper-case SKU token."""
    if not is_word(tok, True):
        raise Err("ARG")
    return tok
