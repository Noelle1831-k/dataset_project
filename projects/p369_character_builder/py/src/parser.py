"""Line tokenizer and validation helpers for the character builder engine."""

RACES = ("human", "elf", "dwarf", "orc")
CLASSES = ("warrior", "mage", "rogue", "cleric")
ATTRS = ("str", "dex", "int", "vit", "level")


def split_line(line):
    """Split a raw protocol line into whitespace separated tokens."""
    parts = []
    cur = []
    for ch in line:
        if ch == " " or ch == "\t" or ch == "\r" or ch == "\n":
            if cur:
                parts.append("".join(cur))
                cur = []
        else:
            cur.append(ch)
    if cur:
        parts.append("".join(cur))
    return parts


def is_int(tok):
    """Return True when tok is an optionally signed decimal integer."""
    if tok is None or len(tok) == 0:
        return False
    start = 0
    if tok[0] == "-" or tok[0] == "+":
        start = 1
        if len(tok) == 1:
            return False
    for i in range(start, len(tok)):
        if tok[i] < "0" or tok[i] > "9":
            return False
    return True


def to_int(tok):
    """Convert a validated integer token, returning 0 when malformed."""
    if not is_int(tok):
        return 0
    sign = 1
    body = tok
    if tok[0] == "-":
        sign = -1
        body = tok[1:]
    elif tok[0] == "+":
        body = tok[1:]
    acc = 0
    for ch in body:
        acc = acc * 10 + (ord(ch) - 48)
    return sign * acc


def is_word(tok, maxlen):
    """Accept non-empty alphanumeric/underscore identifiers up to maxlen."""
    if tok is None:
        return False
    if len(tok) == 0 or len(tok) > maxlen:
        return False
    for ch in tok:
        low = ch.lower()
        if ch == "_":
            continue
        if not (low >= "a" and low <= "z"):
            if not (ch >= "0" and ch <= "9"):
                return False
    return True


def in_range(value, low, high):
    """Inclusive integer range guard."""
    return value >= low and value <= high


def parse_create(args):
    """Validate CREATE arguments, returning a normalized tuple or None."""
    if len(args) != 4:
        return None
    cid, name, race, klass = args[0], args[1], args[2], args[3]
    if not is_word(cid, 16) or not is_word(name, 16):
        return None
    if race not in RACES:
        return None
    if klass not in CLASSES:
        return None
    return (cid, name, race, klass)


def parse_filter(args):
    """Validate optional LIST filters. Returns (race, klass) or None."""
    if len(args) == 0:
        return ("", "")
    if len(args) == 1:
        if args[0] not in RACES and args[0] not in CLASSES:
            return None
        if args[0] in RACES:
            return (args[0], "")
        return ("", args[0])
    if len(args) == 2:
        if args[0] not in RACES or args[1] not in CLASSES:
            return None
        return (args[0], args[1])
    return None
