"""Line tokenizer and primitive argument parsers for FamilyMusicJam."""

ERR_SYNTAX = "SYNTAX"
ERR_ARG = "ARG"
ERR_RANGE = "RANGE"
ERR_DUP = "DUP"
ERR_MISSING = "MISSING"
ERR_EMPTY = "EMPTY"

INSTRUMENTS = ("piano", "drums", "guitar", "bass", "flute", "strings")
FIELDS = ("instrument", "tempo", "start", "duration", "volume", "muted")
SORT_KEYS = ("id", "tempo", "duration", "score")

TEMPO_LOW, TEMPO_HIGH = 40, 240
START_LOW, START_HIGH = 0, 120000
DUR_LOW, DUR_HIGH = 100, 30000
VOL_LOW, VOL_HIGH = 0, 100


def tokenize(line):
    return line.strip().split()


def is_letter(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_alnum(ch):
    return is_letter(ch) or ("0" <= ch <= "9")


def is_int_token(tok):
    if len(tok) == 0 or len(tok) > 9:
        return False
    pos = 1 if tok[0] == "-" else 0
    if pos >= len(tok):
        return False
    for i in range(pos, len(tok)):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return False
    return True


def parse_int(tok):
    if not is_int_token(tok):
        return None
    return int(tok)


def parse_bounded(tok, low, high):
    val = parse_int(tok)
    if val is None:
        return None
    if low is not None and val < low:
        return None
    if high is not None and val > high:
        return None
    return val


def is_instrument(tok):
    return tok.lower() in INSTRUMENTS


def is_field(tok):
    return tok in FIELDS


def valid_id(tok):
    if len(tok) < 1 or len(tok) > 16:
        return False
    if not is_letter(tok[0]):
        return False
    for i in range(1, len(tok)):
        ch = tok[i]
        if is_alnum(ch) or ch == "_" or ch == "-":
            continue
        return False
    return True
