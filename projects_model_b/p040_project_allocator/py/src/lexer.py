"""Line tokenizer and typed argument decoders shared by the CLI."""

MAX_NAME = 16


def tokenize(raw):
    """Split one input line on ASCII whitespace."""
    return raw.strip().split()


def command_of(tokens):
    """Return the canonical upper-case command token."""
    if not tokens:
        return ""
    return tokens[0].upper()


def is_alpha(ch):
    return ("a" <= ch <= "z") or ("A" <= ch <= "Z")


def is_digit(ch):
    return "0" <= ch <= "9"


def valid_name(text, limit=MAX_NAME):
    """Validate the portable ASCII identifier grammar."""
    if len(text) == 0 or len(text) > limit:
        return False
    if not is_alpha(text[0]):
        return False
    for ch in text[1:]:
        if not (is_alpha(ch) or is_digit(ch) or ch == "_"):
            return False
    return True


def parse_int(text, low, high):
    """Strict signed decimal parser with inclusive bounds; None on failure."""
    if text is None or len(text) == 0:
        return None
    start = 1 if text[0] == "-" else 0
    if start == len(text):
        return None
    for ch in text[start:]:
        if not is_digit(ch):
            return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def collect_args(tokens, allowed):
    """Parse key=value tokens into a dictionary, rejecting duplicates/syntax."""
    args = {}
    for token in tokens[1:]:
        if token.count("=") != 1:
            return None
        key, value = token.split("=", 1)
        if len(key) == 0 or len(value) == 0:
            return None
        if key not in allowed or key in args:
            return None
        args[key] = value
    return args


def require(args, keys):
    """Check that every required key exists; return the missing key or None."""
    for key in keys:
        if key not in args:
            return key
    return None
