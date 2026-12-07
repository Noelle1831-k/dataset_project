"""Line tokenizer plus chord, identifier and integer argument parsers."""

ROMANS = ["I", "II", "III", "IV", "V", "VI", "VII"]
KEYS = ["C", "Db", "D", "Eb", "E", "F", "F#", "G", "Ab", "A", "Bb", "B"]
MODES = ["major", "minor"]
EXTS = ["", "7", "9", "6", "sus4", "dim", "aug"]
EXTS_ADD = [0, 30, 55, 10, 20, 40, 50]
BASS_MAX = 3
MAX_ID_LEN = 16
ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_"


def parse_int(tok):
    if not tok:
        return None
    start = 0
    if tok[0] == "-":
        start = 1
    if start >= len(tok):
        return None
    for i in range(start, len(tok)):
        ch = tok[i]
        if ch < "0" or ch > "9":
            return None
    return int(tok)


def valid_id(tok):
    if not tok or len(tok) > MAX_ID_LEN:
        return False
    for ch in tok:
        if ch not in ID_CHARS:
            return False
    return True


def parse_key(tok):
    return tok if tok in KEYS else None


def parse_mode(tok):
    return tok if tok in MODES else None


def parse_chord(tok):
    """Parse a roman-numeral chord token into a canonical chord record."""
    if not tok:
        return None
    body = tok
    bass = 0
    slash = tok.find("/")
    if slash >= 0:
        body = tok[:slash]
        bass = parse_int(tok[slash + 1:])
        if bass is None or bass < 1 or bass > BASS_MAX:
            return None
    roman = None
    minor = False
    for i in range(6, -1, -1):
        upper = ROMANS[i]
        if body.startswith(upper):
            roman = upper
            minor = False
            break
        lower = upper.lower()
        if body.startswith(lower):
            roman = lower
            minor = True
            break
    if roman is None:
        return None
    rest = body[len(roman):]
    ext = -1
    for k in range(len(EXTS)):
        if rest == EXTS[k]:
            ext = k
            break
    if ext < 0:
        return None
    if ext == 5:
        minor = True
    deg = ROMANS.index(roman.upper())
    return {"deg": deg, "minor": minor, "ext": ext, "bass": bass}


def render_chord(ch):
    roman = ROMANS[ch["deg"]]
    if ch["minor"]:
        roman = roman.lower()
    text = roman + EXTS[ch["ext"]]
    if ch["bass"] > 0:
        text = text + "/" + str(ch["bass"])
    return text


def split_chords(tok):
    """Parse a comma separated chord list; None when any element is invalid."""
    if not tok:
        return None
    out = []
    for part in tok.split(","):
        ch = parse_chord(part)
        if ch is None:
            return None
        out.append(ch)
    if len(out) == 0:
        return None
    return out
