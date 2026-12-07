"""Predicate scanning, canonical multi-key sorting, and top-K selection."""

from domain import grade_valid


def sort_key_id(entry):
    return entry.ident


def select_entries(entries, vault, min_strength, grade, order, limit):
    """Filter first, then sort and truncate with deterministic tie-breaks."""
    chosen = []
    for entry in entries:
        if vault is not None and entry.vault != vault:
            continue
        if entry.strength < min_strength:
            continue
        if grade is not None and entry.grade != grade:
            continue
        chosen.append(entry)
    if order == "strength":
        chosen.sort(key=lambda item: (-item.strength, item.ident))
    elif order == "service":
        chosen.sort(key=lambda item: (item.service, item.ident))
    else:
        chosen.sort(key=sort_key_id)
    return chosen[:limit]


def top_entries(entries, count):
    """Return strongest entries, id ascending on equal scores."""
    ranked = sorted(entries, key=lambda item: (-item.strength, item.ident))
    return ranked[:count]


def entry_line(entry):
    return ("ENTRY id=%s vault=%s service=%s strength=%d grade=%s version=%d"
            % (entry.ident, entry.vault, entry.service, entry.strength,
               entry.grade, entry.version))


def render_filter(entries, vault, min_strength, grade, order, limit):
    if grade is not None and not grade_valid(grade):
        return None
    matches = select_entries(entries, vault, min_strength, grade, order, limit)
    lines = [entry_line(item) for item in matches]
    lines.append("COUNT %d" % len(matches))
    return lines
