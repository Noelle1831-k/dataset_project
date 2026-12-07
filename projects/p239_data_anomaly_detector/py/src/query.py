"""Range scans, listing and deterministic order comparators."""

from parser import VALUE_MIN, VALUE_MAX


def order_key(pair):
    """Records sort by value ascending, then by id ascending."""
    return (pair[1], pair[0])


def sorted_pairs(pairs):
    """Stable deterministic listing order."""
    return sorted(pairs, key=order_key)


def in_range(pair, low, high):
    """Inclusive range predicate over the record value."""
    return low <= pair[1] <= high


def scan(dataset, low, high):
    """Collect records inside a value window and sort them deterministically."""
    result = []
    for ident, value in dataset.pairs():
        if in_range((ident, value), low, high):
            result.append((ident, value))
    return sorted_pairs(result)


def bounds_valid(low, high):
    """Bounds must be ordered and inside the legal value domain."""
    if low > high:
        return False
    if low < VALUE_MIN or high > VALUE_MAX:
        return False
    return True


def format_listing(pairs):
    """Render the COUNT header followed by one id/value line per record."""
    lines = ["COUNT " + str(len(pairs))]
    for ident, value in pairs:
        lines.append(ident + " " + str(value))
    return lines


def match_prefix(dataset, prefix):
    """Prefix search used by listing filters over record identifiers."""
    hits = []
    for ident, value in dataset.pairs():
        if ident.startswith(prefix):
            hits.append((ident, value))
    return sorted_pairs(hits)


def pair_less(left, right):
    """Explicit comparator mirroring order_key for callers that need it."""
    if left[1] != right[1]:
        return left[1] < right[1]
    return left[0] < right[0]
