"""Line tokenizer and validated scalar decoders."""
ID_MAX = 16
TOKEN_MAX = 16
MAX_TOKENS = 24
MAX_ID_LEN = 16

def tokenize(line):
    """Split one protocol line on ASCII whitespace."""
    return line.strip().split()

def parse_uint(text, low=0, high=10000):
    """Decode a base-10 unsigned integer inside an inclusive range."""
    if text is None or text == "":
        return None
    if not text.isascii() or not text.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value

def valid_name(text, limit=TOKEN_MAX):
    """Return True for a non-empty id/token made of safe word characters."""
    if text is None or len(text) < 1 or len(text) > limit:
        return False
    for char in text:
        if not (char.isascii() and (char.isalnum() or char in "_-")):
            return False
    return True

def command_name(token):
    """Normalize a command token for dispatch."""
    return token.upper() if token else ""

def normalize_metric(text):
    """Map accepted metric spellings to their canonical token."""
    if text is None:
        return None
    key = text.lower()
    if key == "jaccard":
        return "jaccard"
    if key == "cosine":
        return "cosine"
    return None

def integer_token(text, low, high):
    """Alias with a protocol-oriented name for integer decoding."""
    return parse_uint(text, low, high)
