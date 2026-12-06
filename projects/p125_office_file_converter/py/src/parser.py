"""Tokenisation, primitive parsing and conversion-domain validation."""

FORMATS = ("DOCX", "PDF", "XLSX", "CSV", "PPTX", "PNG", "JPG", "TXT")
DEFAULT_PRIORITY = 40
MAX_BYTES = 1000000000
MAX_PAGES = 10000

BASE_COST = {
    ("DOCX", "PDF"): 40, ("DOCX", "TXT"): 22, ("DOCX", "PNG"): 70,
    ("XLSX", "CSV"): 18, ("XLSX", "PDF"): 44,
    ("CSV", "XLSX"): 26, ("CSV", "PDF"): 34,
    ("PPTX", "PDF"): 52, ("PPTX", "PNG"): 78,
    ("PNG", "JPG"): 30, ("PNG", "PDF"): 48,
    ("JPG", "PNG"): 32, ("JPG", "PDF"): 50,
    ("PDF", "DOCX"): 60, ("PDF", "TXT"): 28,
    ("PDF", "PNG"): 66, ("PDF", "JPG"): 62,
}

LOSS = {"JPG": 12, "PNG": 6, "TXT": 5, "CSV": 3}
ID_CHARS = "abcdefghijklmnopqrstuvwxyz0123456789_-"


class Err(Exception):
    """Protocol-level error carrying a stable ERR code."""

    def __init__(self, code):
        Exception.__init__(self, code)
        self.code = code


def tokenize(line):
    return line.strip().split()


def expect_args(tokens, count):
    if len(tokens) != count:
        raise Err("SYNTAX")
    return tokens


def is_int_token(tok):
    if not tok:
        return False
    start = 1 if tok[0] in "+-" else 0
    if start >= len(tok):
        return False
    index = start
    while index < len(tok):
        if tok[index] < "0" or tok[index] > "9":
            return False
        index += 1
    return True


def parse_int(tok, low, high):
    if not is_int_token(tok):
        raise Err("ARG")
    value = int(tok)
    if value < low or value > high:
        raise Err("RANGE")
    return value


def validate_id(tok):
    if len(tok) < 1 or len(tok) > 24:
        raise Err("ID")
    for ch in tok:
        if ch not in ID_CHARS:
            raise Err("ID")
    return tok


def parse_format(tok):
    upper = tok.upper()
    if upper not in FORMATS:
        raise Err("FORMAT")
    return upper


def resolve_conversion(src_tok, dst_tok):
    src = parse_format(src_tok)
    dst = parse_format(dst_tok)
    if src == dst:
        raise Err("SAME")
    if (src, dst) not in BASE_COST:
        raise Err("UNSUPPORTED")
    return src, dst


def cost_of(src, dst, nbytes, pages):
    base = BASE_COST[(src, dst)]
    size_part = nbytes // 4096
    page_part = pages * 7
    return base + size_part + page_part


def quality_of(dst, nbytes):
    penalty = LOSS.get(dst, 2)
    if nbytes > 5000000:
        penalty += 4
    score = 100 - penalty
    if score < 0:
        score = 0
    return score
