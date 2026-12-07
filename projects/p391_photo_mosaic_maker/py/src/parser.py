"""Strict token and scalar parsing for the mosaic command language."""

import re

ID_PATTERN = re.compile(r"^[A-Za-z][A-Za-z0-9_]{0,15}$")
INT_PATTERN = re.compile(r"^[+-]?\d+$")


def tokenize(line):
    """Split a protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_integer(text, low, high):
    """Return (value, None) or (None, error_code) using strict decimal syntax."""
    if not INT_PATTERN.match(text):
        return None, "BAD_INT"
    digits = text[1:] if text[:1] in ("+", "-") else text
    if len(digits) > 12:
        return None, "RANGE"
    value = int(text, 10)
    if value < low or value > high:
        return None, "RANGE"
    return value, None


def parse_identifier(text):
    """Validate a source-tile identifier without changing its spelling."""
    if not ID_PATTERN.match(text):
        return None
    return text


def parse_style(text):
    """Parse an optional canvas effect selector."""
    value, error = parse_integer(text, 0, 2)
    if error is not None:
        return None, error
    return value, None


def parse_scaled_span(size, scale):
    """Compute the deterministic integer span of a scaled tile."""
    span = (size * scale) // 100
    return span if span > 0 else 1


def clip_interval(start, span, limit):
    """Clip a half-open span to [0, limit), returning (lo, hi) or None."""
    lo = max(0, start)
    hi = min(limit - 1, start + span - 1)
    if lo > hi:
        return None
    return lo, hi
