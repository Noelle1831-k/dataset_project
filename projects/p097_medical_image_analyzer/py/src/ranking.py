"""Deterministic multi-key ranking and top-K selection."""

from parser import tier_of


def comparator_key(lesion):
    """Primary: severity desc. Secondary: area desc. Tertiary: lid asc."""
    return (-lesion.sev_bp, -lesion.area, lesion.lid)


def rank_all(lesions):
    return sorted(lesions, key=comparator_key)


def top_k(lesions, k):
    ordered = rank_all(lesions)
    limit = k if k < len(ordered) else len(ordered)
    trimmed = ordered[:limit]
    return trimmed


def cmd_rank(store, args):
    from query import parse_rank_args
    k = parse_rank_args(args)
    if k is None:
        return "ERR ARG"
    lesions = store.all_lesions()
    if not lesions:
        return "RANK EMPTY"
    lines = []
    pos = 0
    for lesion in top_k(lesions, k):
        pos += 1
        lines.append("RANK " + str(pos) + " " + lesion.lid + " " + lesion.sid
                     + " " + str(lesion.sev_bp))
    return "\n".join(lines)


def best_of(lesions):
    if not lesions:
        return None
    ordered = rank_all(lesions)
    return ordered[0]


def worst_tier(lesions):
    if not lesions:
        return "MINIMAL"
    ordered = rank_all(lesions)
    head = ordered[0]
    return tier_of(head.sev_bp)


def average_area(lesions):
    if not lesions:
        return 0
    total = 0
    for lesion in lesions:
        total += lesion.area
    return total // len(lesions)
