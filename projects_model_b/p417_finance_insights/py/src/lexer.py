"""Line tokenization and primitive validation."""
MAX_AMOUNT = 1_000_000_000
MAX_ID = 24


def tokenize(line):
    """Split a non-blank line into an upper-case verb and argument strings."""
    parts = line.strip().split()
    if not parts:
        return None
    return parts[0].upper(), parts[1:]


def parse_int(text, low, high):
    """Decode a strict base-10 integer within inclusive bounds."""
    if not text or text[0] in "+" or any(ch not in "0123456789" for ch in text):
        return None
    try:
        value = int(text)
    except ValueError:
        return None
    if value < low or value > high:
        return None
    return value


def valid_ident(text, limit=MAX_ID):
    """Accept short ASCII identifiers used by accounts and transactions."""
    if not text or len(text) > limit:
        return False
    for ch in text:
        if not (ch.isalnum() or ch in "_-"):
            return False
    return True


def valid_label(text, limit=24):
    """Labels are lower-case storage tokens with no whitespace."""
    return valid_ident(text, limit)


def normalize_kind(text):
    """Return a canonical transaction kind or None."""
    kind = text.lower()
    if kind in ("income", "expense"):
        return kind
    return None


def command_arity(command, count):
    """Reject commands whose argument count differs from the table schema."""
    expected = {"ACCOUNT": 2, "RECORD": 5, "UPDATE": 3,
                "REMOVE": 1, "FILTER": 4, "REPORT": 1, "ROLLBACK": 1}
    if command == "REPORT":
        return count in (1, 2)
    return expected.get(command) == count
