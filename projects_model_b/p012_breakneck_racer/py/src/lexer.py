"""Line tokenizer and typed scalar decoders for the Breakneck Racer CLI."""

MAX_TOKENS = 12
MAX_LINE = 240


class Fault(Exception):
    """A recoverable protocol or domain failure carrying an ERR code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def _strip(token):
    return token.strip()


def parse_line(line):
    """Return (uppercase command, key=value dict), ignoring blank lines."""
    text = line.strip()
    if not text:
        return None, None
    if len(text) > MAX_LINE:
        raise Fault("SYNTAX")
    words = text.split()
    if len(words) > MAX_TOKENS or words[0] == "":
        raise Fault("SYNTAX")
    command = words[0]
    if not command.isalpha() or not command.isupper():
        raise Fault("SYNTAX")
    args = {}
    for word in words[1:]:
        if "=" not in word:
            raise Fault("SYNTAX")
        key, raw = word.split("=", 1)
        if not key or not key.islower() or not raw or key in args:
            raise Fault("SYNTAX")
        args[key] = _strip(raw)
    return command, args


def parse_sign(raw):
    """Decode an optional sign without accepting whitespace or plus signs."""
    if raw.startswith("-"):
        return -1, raw[1:]
    return 1, raw


def parse_int(raw):
    """Strict decimal decoder; overflow is treated as an argument error."""
    sign, body = parse_sign(raw)
    if not body or not body.isdigit():
        raise Fault("ARG")
    value = sign * int(body)
    if value < -2147483648 or value > 2147483647:
        raise Fault("ARG")
    return value


def int_in(raw, low, high):
    """Decode an integer and enforce an inclusive domain range."""
    value = parse_int(raw)
    if value < low or value > high:
        raise Fault("RANGE")
    return value


def token_in(raw, low=1, high=15):
    """Validate a canonical lowercase identifier token."""
    if len(raw) < low or len(raw) > high:
        raise Fault("ARG")
    for ch in raw:
        if not (ch.islower() or ch.isdigit() or ch in "_-"):
            raise Fault("ARG")
    return raw


def require_keys(args, required, optional=()):
    """Reject unknown keys and report missing required keys as ARG."""
    allowed = set(required) | set(optional)
    for key in args:
        if key not in allowed:
            raise Fault("SYNTAX")
    for key in required:
        if key not in args:
            raise Fault("ARG")
