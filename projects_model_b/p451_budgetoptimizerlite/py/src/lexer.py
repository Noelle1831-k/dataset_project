"""Tokenizer and typed scalar decoders for the BudgetOptimizerLite CLI."""

MAX_ID_LEN = 16
MIN_AMOUNT = 1
MAX_AMOUNT = 100000000
MAX_BPS = 100000


class LexError(Exception):
    """Signals a token that fails type or range validation."""


def split_tokens(line):
    """Split a raw input line into whitespace separated tokens."""
    return line.strip().split()


def is_identifier(tok):
    """Return True when tok is a legal lowercase envelope identifier."""
    if not tok or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if not ("a" <= ch <= "z" or "0" <= ch <= "9" or ch == "_"):
            return False
    return tok[0].isalnum()


def decode_int(tok, low, high):
    """Decode a signed decimal token inside [low, high] or raise LexError."""
    if not tok:
        raise LexError("empty")
    body = tok[1:] if tok[0] in "+-" else tok
    if not body or not body.isdigit():
        raise LexError("not-int")
    if len(body) > 12:
        raise LexError("overflow")
    value = int(tok)
    if value < low or value > high:
        raise LexError("range")
    return value


ARITY = {
    "REGISTER": (2,),
    "SPEND": (2,),
    "ADJUST": (2,),
    "REMOVE": (1,),
    "ROLLBACK": (1,),
    "FILTER": (1, 2, 3),
    "REPORT": (0,),
    "EXIT": (0,),
    "QUIT": (0,),
}

USAGE = {
    "REGISTER": "REGISTER <id> <limit>",
    "SPEND": "SPEND <id> <amount>",
    "ADJUST": "ADJUST <id> <delta>",
    "REMOVE": "REMOVE <id>",
    "ROLLBACK": "ROLLBACK <steps>",
    "FILTER": "FILTER <mode> [min_bps] [max_bps]",
    "REPORT": "REPORT",
}


def is_known(head):
    """Return True when head is one of the declared command verbs."""
    return head in ARITY


def arity_ok(head, nargs):
    """Check the declared argument count for a command head."""
    allowed = ARITY.get(head)
    if allowed is None:
        return False
    return nargs in allowed
