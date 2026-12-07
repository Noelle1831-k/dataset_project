"""Deterministic ranking: value descending, then variable name ascending."""


def precedes(left, right):
    """True when `left` must appear before `right` in the ranking."""
    if left[1] != right[1]:
        return left[1] > right[1]
    if left[0] != right[0]:
        return left[0] < right[0]
    return False


def sort_ranked(items):
    """Stable insertion sort over (name, value) pairs, no library sort."""
    acc = []
    for pair in items:
        acc.append(pair)
        pos = len(acc) - 1
        while pos > 0:
            cur = acc[pos]
            prev = acc[pos - 1]
            if not precedes(cur, prev):
                break
            acc[pos] = prev
            acc[pos - 1] = cur
            pos -= 1
    return acc


def trim(sorted_items, k):
    """Keep at most k leading pairs; negative k yields an empty slice."""
    if k <= 0:
        return []
    if k >= len(sorted_items):
        return sorted_items
    return sorted_items[:k]


def rank_lines(items, k):
    """Render `R <pos> <name> <value>` rows for the top-k variables."""
    ranked = trim(sort_ranked(items), k)
    lines = []
    pos = 1
    for name, value in ranked:
        lines.append("R " + str(pos) + " " + name + " " + str(value))
        pos += 1
    return lines


def worst(items):
    """Return the last ranked pair, or None when the set is empty."""
    ranked = sort_ranked(items)
    if not ranked:
        return None
    return ranked[-1]
