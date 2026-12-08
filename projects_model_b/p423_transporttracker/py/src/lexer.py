"""Line lexer: whitespace tokenizing, typed decoders and bounds validation."""

ERR_SYNTAX = "ERR SYNTAX"
ERR_BADARG = "ERR BADARG"
ERR_NOTFOUND = "ERR NOTFOUND"
ERR_EXISTS = "ERR EXISTS"
ERR_EMPTY = "ERR EMPTY"
ERR_RANGE = "ERR RANGE"
MAX_TOKENS = 16
MAX_ROLLBACK = 1000000


class LexError(Exception):
    """Protocol violation carrying a canonical error code."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = detail


def is_ascii_word(tok):
    """True when every character is ASCII alnum, dash or underscore."""
    for ch in tok:
        low = "a" <= ch <= "z"
        up = "A" <= ch <= "Z"
        num = "0" <= ch <= "9"
        if not (low or up or num or ch == "-" or ch == "_"):
            return False
    return True


def is_int_token(tok):
    """True for a strict signed decimal integer literal."""
    if not tok:
        return False
    body = tok[1:] if tok[0] in "+-" else tok
    if not body:
        return False
    for ch in body:
        if ch < "0" or ch > "9":
            return False
    return True


def tokenize(line):
    """Split one protocol line into raw tokens; blank lines yield []."""
    return line.strip().split()


def decode_int(tok, lo, hi):
    """Decode a bounded integer token or raise BADARG."""
    if not is_int_token(tok):
        raise LexError(ERR_BADARG, tok)
    value = int(tok, 10)
    if value < lo or value > hi:
        raise LexError(ERR_BADARG, tok)
    return value


def decode_word(tok, lo_len, hi_len):
    """Validate an identifier-like word of bounded length."""
    if len(tok) < lo_len or len(tok) > hi_len or not is_ascii_word(tok):
        raise LexError(ERR_BADARG, tok)
    return tok


def decode_pairs(tokens, allowed, min_count, max_count):
    """Decode distinct key=value pairs within the allowed key set."""
    if len(tokens) < min_count or len(tokens) > max_count:
        raise LexError(ERR_SYNTAX, "pairs")
    out = {}
    for tok in tokens:
        if tok.count("=") != 1:
            raise LexError(ERR_SYNTAX, tok)
        key, _, val = tok.partition("=")
        if key not in allowed or key in out or not val:
            raise LexError(ERR_SYNTAX, tok)
        out[key] = val
    return out
