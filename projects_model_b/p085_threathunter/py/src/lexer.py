"""Line lexer and typed token decoders for ThreatHunter."""


class InputError(Exception):
    """Carries a stable protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def tokenize(line):
    """Split a stripped input line into whitespace-delimited tokens."""
    return line.split()


def parse_args(tokens):
    """Decode key=value tokens into a dictionary with duplicate protection."""
    args = {}
    for token in tokens:
        if token.count("=") != 1:
            raise InputError("SYNTAX")
        key, value = token.split("=", 1)
        if not key or key in args:
            raise InputError("BAD_ARG")
        args[key] = value
    return args


def _digits(raw):
    if not raw:
        return False
    for char in raw:
        if char < "0" or char > "9":
            return False
    return True


def decode_int(raw):
    """Return a non-negative base-10 integer or raise BAD_ARG."""
    if not _digits(raw):
        raise InputError("BAD_ARG")
    return int(raw)


def bounded(value, low, high):
    """Validate an inclusive integer range."""
    if value < low or value > high:
        raise InputError("BAD_ARG")
    return value


def decode_id(raw):
    """Validate and return a threat identifier."""
    if not raw or len(raw) > 24:
        raise InputError("BAD_ARG")
    for char in raw:
        if not (_is_alnum(char) or char in "_-"):
            raise InputError("BAD_ARG")
    return raw


def decode_text(raw):
    """Validate a source or host label."""
    if not raw or len(raw) > 32:
        raise InputError("BAD_ARG")
    for char in raw:
        if not (_is_alnum(char) or char in "-_.:/@"):
            raise InputError("BAD_ARG")
    return raw


def _is_alnum(char):
    return "a" <= char <= "z" or "A" <= char <= "Z" or "0" <= char <= "9"


def require(args, key):
    """Fetch a required argument or raise BAD_ARG."""
    value = args.get(key)
    if value is None:
        raise InputError("BAD_ARG")
    return value


def ensure_known(args, allowed):
    """Reject any argument key outside the command's allow-list."""
    for key in args:
        if key not in allowed:
            raise InputError("BAD_ARG")
