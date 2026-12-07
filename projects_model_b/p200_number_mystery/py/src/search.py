"""Predicate scanning, deterministic multi-key ordering and top-K cuts."""


def _matches(entry, minimum, maximum, parity):
    """Range and parity predicate with explicit branch guards."""
    if entry.value < minimum or entry.value > maximum:
        return False
    if parity == "any":
        return True
    is_even = entry.value % 2 == 0
    if parity == "even":
        return is_even
    return not is_even


def sort_entries(entries, order):
    """Ascending (value, id), or descending value with ascending id ties."""
    if order == "desc":
        return sorted(entries, key=lambda entry: (-entry.value, entry.ident))
    return sorted(entries, key=lambda entry: (entry.value, entry.ident))


def filter_entries(entries, minimum, maximum, parity, order, top):
    """Return selected clues, their sum, and the effective requested K."""
    selected = []
    for entry in entries:
        if _matches(entry, minimum, maximum, parity):
            selected.append(entry)
    ordered = sort_entries(selected, order)
    if top > 0:
        ordered = ordered[:top]
    total = 0
    for entry in ordered:
        total += entry.value
    return ordered, total, (top if top > 0 else 0)
