"""Line tokenization plus strict lexical and integer validation."""
MAX_TOKENS = 8
MAX_ID_LEN = 32
MAX_PATH_LEN = 80


def tokenize(line):
    """Split a protocol line on arbitrary whitespace."""
    return line.strip().split()


def valid_identifier(text):
    """Identifiers contain only letters, digits, underscore, and dash."""
    if not text or len(text) > MAX_ID_LEN:
        return False
    for char in text:
        if not (char.isalnum() or char in "_-"):
            return False
    return True


def valid_path(text):
    """Repository paths use a deliberately small portable alphabet."""
    if not text or len(text) > MAX_PATH_LEN:
        return False
    for char in text:
        if not (char.isalnum() or char in "._/-"):
            return False
    return True


def parse_uint(text, low, high):
    """Parse an ASCII decimal integer and enforce inclusive bounds."""
    if not text:
        return None
    value = 0
    for char in text:
        if char < "0" or char > "9":
            return None
        value = value * 10 + (ord(char) - 48)
        if value > high:
            return None
    if value < low:
        return None
    return value


def command_of(tokens):
    """Return the uppercase command word, or None for an empty token list."""
    if not tokens:
        return None
    return tokens[0].upper()


def valid_id_path_tokens(tokens):
    """Validate the shared id/path pair used by registration."""
    if len(tokens) < 2:
        return False
    return valid_identifier(tokens[0]) and valid_path(tokens[1])
