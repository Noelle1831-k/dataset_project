"""Tokenizer, command table, and primitive argument validation."""

MAX_CAT = 16
MAX_CENTS = 10 ** 15

ERR_SYNTAX = "ERR SYNTAX"
ERR_ARGS = "ERR ARGS"
ERR_DUP = "ERR DUP"
ERR_DOMAIN = "ERR DOMAIN"
ERR_MISSING = "ERR MISSING"

COMMANDS = (
    "INCOME", "EXPENSE", "DEL", "SETGOAL", "LIST", "REPORT",
    "OPTIMIZE", "SUGGEST", "UNDO", "STATS",
)

MIN_ARGC = {
    "INCOME": 3, "EXPENSE": 4, "DEL": 2, "SETGOAL": 3,
    "OPTIMIZE": 2, "SUGGEST": 2,
}


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.strip().split()


def is_int_token(tok):
    """Accept canonical decimal integers, optionally negative."""
    if not tok:
        return False
    body = tok[1:] if tok[0] == "-" else tok
    if not body or not body.isdigit():
        return False
    if len(body) > 1 and body[0] == "0":
        return False
    return len(body) < 20


def to_cents(tok):
    """Convert a validated integer token, else return None."""
    if not is_int_token(tok):
        return None
    return int(tok)


def valid_cat(cat):
    """Categories are lowercase words of at most 16 characters."""
    if not cat or len(cat) > MAX_CAT:
        return False
    for ch in cat:
        if not (ch.islower() or ch.isdigit() or ch == "_"):
            return False
    return True


def valid_id(ident):
    """Entity ids mix letters, digits, dash and underscore (max 12)."""
    if not ident or len(ident) > 12:
        return False
    for ch in ident:
        if not (ch.isalnum() or ch in "-_"):
            return False
    return True


def arity_error(cmd, toks):
    """Return an arity error code when the token count is wrong."""
    if cmd in MIN_ARGC:
        if len(toks) != MIN_ARGC[cmd]:
            return ERR_ARGS
        return None
    if len(toks) > 2:
        return ERR_ARGS
    return None
