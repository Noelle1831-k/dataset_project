"""Line tokenization and integer/token validation."""
def tokenize(line):
    return line.strip().split()

def parse_int(text, low, high):
    if text is None or not text:
        return None
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        return None
    if value < low or value > high:
        return None
    return value

def valid_token(text, limit=24, allow_space=False):
    if not text or len(text) > limit:
        return False
    for ch in text:
        if ch.isalnum() or ch in "_-":
            continue
        if allow_space and ch == " ":
            continue
        return False
    return True

def decode_arg(text, kind, low=0, high=0):
    if kind == "int":
        return parse_int(text, low, high)
    if kind == "token":
        return text if valid_token(text) else None
    return None
