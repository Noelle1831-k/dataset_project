def tokenize_line(raw_line: str) -> list[str]:
    stripped = raw_line.strip()
    if not stripped:
        return []
    return stripped.split()


def parse_pos_int(tok: str) -> int | None:
    if not tok:
        return None
    if tok[0] == "+":
        tok = tok[1:]
    if not tok or not tok.isdigit():
        return None
    val = int(tok)
    if val <= 0:
        return None
    return val


def validate_arity(tokens: list[str], expected: int) -> bool:
    if len(tokens) != expected:
        return False
    return True


def parse_range_bounds(tok_lo: str, tok_hi: str) -> tuple[int, int] | None:
    lo = parse_pos_int(tok_lo)
    hi = parse_pos_int(tok_hi)
    if lo is None or hi is None:
        return None
    if lo > hi:
        return None
    return (lo, hi)
