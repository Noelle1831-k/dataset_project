"""Predicate filtering, deterministic ordering and category ranking."""
from domain import STATES


def state_matches(piece, wanted):
    """Evaluate a board-state predicate, including placed/any aliases."""
    actual = piece.state()
    if wanted == "any":
        return True
    if wanted == "placed":
        return piece.slot > 0
    return actual == wanted


def filter_pieces(registry, cat=None, state=None):
    """Return matching pieces sorted by id for stable multi-key output."""
    selected = []
    for piece in registry.pieces.values():
        if cat is not None and piece.cat != cat:
            continue
        if state is not None and not state_matches(piece, state):
            continue
        selected.append(piece)
    return sorted(selected, key=lambda piece: piece.id)


def leaderboard_rows(registry, limit):
    """Aggregate categories and rank by score, solved, then category name."""
    groups = {}
    for piece in registry.pieces.values():
        row = groups.get(piece.cat)
        if row is None:
            row = {"cat": piece.cat, "pieces": 0, "solved": 0, "score": 0}
            groups[piece.cat] = row
        row["pieces"] += 1
        row["solved"] += 1 if piece.state() == "solved" else 0
        row["score"] += piece.score()
    rows = sorted(groups.values(), key=lambda row: (-row["score"], -row["solved"], row["cat"]))
    return rows[:limit]


def state_name_allowed(value):
    """Expose the accepted caliber of filter states."""
    return value in STATES or value in ("placed", "any")
