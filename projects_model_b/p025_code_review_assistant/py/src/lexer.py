import re

ID_RE = re.compile(r"^[A-Za-z0-9_-]{1,16}$")
RULE_RE = re.compile(r"^[A-Z0-9_]{2,16}$")
LANGS = ("py", "js", "cpp", "c")
SORTS = ("id", "risk", "line")


def parse_int(text, low, high):
    try:
        value = int(text, 10)
    except (TypeError, ValueError):
        raise ValueError("ARG")
    if value < low or value > high:
        raise ValueError("RANGE")
    return value


def validate_id(value):
    if not ID_RE.match(value or ""):
        raise ValueError("ARG")
    return value


def parse_line(line):
    parts = line.split()
    if not parts:
        return None, None
    command = parts[0].upper()
    if "=" in command or not command.isalpha():
        raise ValueError("SYNTAX")
    args = {}
    for part in parts[1:]:
        if "=" not in part:
            raise ValueError("SYNTAX")
        key, value = part.split("=", 1)
        key = key.lower()
        if not key or key in args:
            raise ValueError("SYNTAX")
        args[key] = value
    return command, args


def only_keys(args, allowed):
    if any(key not in allowed for key in args):
        raise ValueError("ARG")


def required(args, key):
    if key not in args:
        raise ValueError("ARG")
    return args[key]


def optional(args, key, default=None):
    return args.get(key, default)
