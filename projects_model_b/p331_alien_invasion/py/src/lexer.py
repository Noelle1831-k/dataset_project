"""Strict line tokenizer and scalar decoders for the invasion engine."""


def tokenize(line):
    """Return a command dict, or an ERR line for malformed input."""
    text = line.strip()
    if not text:
        return None
    parts = text.split()
    command = parts[0].upper()
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return {"error": "ERR SYNTAX_ARGS"}
        key, value = token.split("=")
        if not key or not value:
            return {"error": "ERR SYNTAX_ARGS"}
        key = key.lower()
        if key in args:
            return {"error": "ERR DUP_KEY key=" + key}
        args[key] = value
    return {"cmd": command, "args": args}


def check_keys(command, allowed):
    """Reject keys outside the command's explicit argument table."""
    for key in command["args"]:
        if key not in allowed:
            return "ERR UNKNOWN_KEY key=" + key
    return None


def parse_int(raw, key, low, high):
    """Parse a decimal integer without locale or underscore shortcuts."""
    sign = 1
    body = raw
    if body.startswith("-"):
        sign = -1
        body = body[1:]
    elif body.startswith("+"):
        body = body[1:]
    if not body or not body.isdigit():
        return None, "ERR BAD_ARG key=" + key
    value = sign * int(body)
    if value < low or value > high:
        return None, "ERR BAD_ARG key=" + key
    return value, None


def require(args, key):
    """Fetch a required argument or return a stable missing-argument error."""
    if key not in args:
        return None, "ERR MISSING_ARG key=" + key
    return args[key], None
