"""Lexical decoding and primitive validation for the expression protocol."""

import string


def parse_line(line):
    parts = line.strip().split()
    if not parts:
        return None, "SYNTAX", {}
    command = parts[0].upper()
    if not command.isalpha():
        return None, "SYNTAX", {}
    args = {}
    for token in parts[1:]:
        if token.count("=") != 1:
            return None, "SYNTAX", {}
        key, value = token.split("=")
        if not key or not value or key in args:
            return None, "SYNTAX", {}
        args[key] = value
    return command, None, args


def to_int(raw, lo, hi, default=None):
    if raw is None:
        if default is not None:
            return default, None
        return None, "ARG"
    body = raw[1:] if raw.startswith("-") else raw
    if not body or not body.isdigit():
        return None, "TYPE"
    value = int(raw)
    if value < lo or value > hi:
        return None, "RANGE"
    return value, None


def read_text(args, key, limit, required=True, default=None):
    raw = args.get(key)
    if raw is None:
        if required:
            return None, "ARG"
        return default, None
    if len(raw) > limit:
        return None, "RANGE"
    allowed = set(string.ascii_letters + string.digits + "_-")
    if any(ch not in allowed for ch in raw):
        return None, "SYNTAX"
    return raw, None


def has_unknown(args, allowed):
    return any(key not in allowed for key in args)
