"""Predicate filtering, ranked projection and top-K selection."""

from domain import KNOWN_STATUSES
from lexer import LexError
from metrics import compute_score, format_result, format_row


def resolve_status(raw):
    """Normalise a status filter, accepting ALL or a known status."""
    upper = raw.upper()
    if upper == "ALL":
        return None
    if upper not in KNOWN_STATUSES:
        raise LexError("ARG")
    return upper


def matches(workspace, min_score, status_filter):
    """Predicate: score threshold then optional lifecycle equality."""
    if compute_score(workspace) < min_score:
        return False
    if status_filter is not None and workspace.status != status_filter:
        return False
    return True


def rank(workspaces):
    """Sort by score descending, then identifier ascending."""
    decorated = []
    for workspace in workspaces:
        decorated.append((compute_score(workspace), workspace))
    decorated.sort(key=lambda pair: (-pair[0], pair[1].eid))
    return decorated


def top_k(decorated, limit):
    """Truncate a ranked list to at most `limit` rows."""
    if limit is None or limit >= len(decorated):
        return decorated
    return decorated[:limit]


def run_filter(registry, min_score, status_filter, limit):
    """Apply the predicate, ranking and projection in one pass."""
    selected = []
    for workspace in registry.all():
        if matches(workspace, min_score, status_filter):
            selected.append(workspace)
    decorated = top_k(rank(selected), limit)
    lines = [format_result([workspace for _, workspace in decorated])]
    rank_no = 0
    while rank_no < len(decorated):
        score, workspace = decorated[rank_no]
        lines.append(format_row(rank_no + 1, workspace))
        rank_no += 1
    return lines
