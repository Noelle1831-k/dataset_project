"""Tokenizer and typed decoders for the symptom analyzer protocol."""
import re

ID_RE = re.compile(r"^[A-Za-z0-9_]{1,24}$")
NAME_RE = re.compile(r"^[A-Za-z][A-Za-z0-9_-]{1,23}$")
SYM_RE = re.compile(r"^[a-z][a-z0-9_]{1,11}$")

MAX_SYMS = 8
FIELD_KEYS = ("acuity", "weight", "symptoms")


def tokenize(line):
    """Split a raw input line into whitespace-delimited tokens."""
    return line.strip().split()


def decode_bound(text, low, high):
    """Decode an integer inside [low, high]; None when malformed or out of range."""
    if not text:
        return None
    body = text[1:] if text[0] in "+-" else text
    if not body or not body.isdigit():
        return None
    value = int(text)
    if value < low or value > high:
        return None
    return value


def decode_symptoms(text):
    """Decode a comma list into sorted unique lowercase symptom tokens."""
    if not text:
        return None
    parts = text.split(",")
    if len(parts) > MAX_SYMS:
        return None
    found = []
    for part in parts:
        if not SYM_RE.match(part):
            return None
        if part not in found:
            found.append(part)
    found.sort()
    return found


def decode_fields(tokens):
    """Decode `key=value` update assignments, returning (fields, error)."""
    fields = {}
    if not tokens:
        return None, "SYNTAX"
    for token in tokens:
        if "=" not in token:
            return None, "BAD_FIELD"
        key, _, raw = token.partition("=")
        if key not in FIELD_KEYS or key in fields:
            return None, "BAD_FIELD"
        fields[key] = raw
    return fields, None


def decode_symptom_set(text):
    """Return the sorted unique set behind a comma list, or None."""
    symptoms = decode_symptoms(text)
    return None if symptoms is None else set(symptoms)
