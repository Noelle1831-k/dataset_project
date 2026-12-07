"""Lexical helpers for the dependency console."""


class CliError(Exception):
    """A recoverable protocol error with a stable code and detail."""

    def __init__(self, code, detail=""):
        super().__init__(code)
        self.code = code
        self.detail = str(detail)


def fail(code, detail=""):
    """Raise one protocol error."""
    raise CliError(code, detail)


def tokenize(line):
    """Split a stripped input line on arbitrary whitespace."""
    return line.strip().split()


def is_ident(token):
    """Return whether token is a legal case-sensitive entity ID."""
    if not (1 <= len(token) <= 24):
        return False
    for ch in token:
        if not (ch.isalnum() or ch in "_.:-"):
            return False
    return True


def parse_ident(token):
    """Validate and return an entity ID."""
    if not is_ident(token):
        fail("ID", token)
    return token


def parse_int(token, low, high, name):
    """Decode an unsigned decimal integer and enforce inclusive bounds."""
    if not token or any(ch < "0" or ch > "9" for ch in token):
        fail("ARGS", name + "=" + token)
    value = int(token, 10)
    if value < low or value > high:
        fail("RANGE", name + "=" + str(value))
    return value


def parse_deps(token):
    """Decode a comma list, where a lone dash denotes an empty list."""
    if token == "-":
        return []
    parts = token.split(",")
    if not parts or any(not part for part in parts):
        fail("ARGS", "deps=" + token)
    result = []
    seen = set()
    for part in parts:
        ident = parse_ident(part)
        if ident in seen:
            fail("DUP_DEP", ident)
        seen.add(ident)
        result.append(ident)
    return result


def parse_options(tokens, allowed):
    """Decode key=value tokens, rejecting unknown and repeated keys."""
    options = {}
    for token in tokens:
        if "=" not in token:
            fail("ARGS", "option=" + token)
        key, value = token.split("=", 1)
        if key not in allowed:
            fail("OPT", key)
        if key in options:
            fail("DUP_OPT", key)
        if value == "":
            fail("ARGS", key + "=")
        options[key] = value
    return options


def require_count(tokens, count, usage):
    """Enforce an exact positional argument count."""
    if len(tokens) != count:
        fail("ARGS", usage)
    return tokens
