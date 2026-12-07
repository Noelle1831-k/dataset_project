"""Line tokenizer plus primitive integer, identifier and enum parsers."""

TYPES = ("GRUNT", "HEAVY", "SNIPER", "BOSS")
WEAPONS = ("PISTOL", "RIFLE", "SHOTGUN")
COMMANDS = (
    "INIT", "SPAWN", "ENGAGE", "COVER", "STEP", "UNDO",
    "LIST", "QUERY", "RANK", "STATS", "QUIT",
)
STANCES = ("ON", "OFF", "TOGGLE")


def tokenize(line):
    return line.strip().split()


def token_upper(tok):
    if tok is None:
        return ""
    return tok.strip().upper()


def is_digit(ch):
    return "0" <= ch <= "9"


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def parse_int(tok):
    if tok is None or len(tok) == 0:
        return (False, 0)
    pos = 0
    sign = 1
    if tok[0] == "+" or tok[0] == "-":
        if tok[0] == "-":
            sign = -1
        pos = 1
        if pos == len(tok):
            return (False, 0)
    value = 0
    while pos < len(tok):
        ch = tok[pos]
        if not is_digit(ch):
            return (False, 0)
        value = value * 10 + (ord(ch) - 48)
        if value > 1000000000:
            return (False, 0)
        pos += 1
    return (True, sign * value)


def parse_range(tok, low, high):
    ok, value = parse_int(tok)
    if not ok:
        return (False, 0)
    if value < low or value > high:
        return (False, 0)
    return (True, value)


def valid_id(tok):
    if tok is None or len(tok) < 1 or len(tok) > 8:
        return False
    pos = 0
    while pos < len(tok):
        ch = tok[pos]
        if not (is_alpha(ch) or is_digit(ch) or ch == "_"):
            return False
        pos += 1
    return True


def valid_type(tok):
    return token_upper(tok) in TYPES


def valid_weapon(tok):
    return token_upper(tok) in WEAPONS


def is_command(tok):
    return token_upper(tok) in COMMANDS
