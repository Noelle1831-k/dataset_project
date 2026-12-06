"""Deterministic multi-key ordering and top-K ranking helpers."""


def order_key(rc):
    """Sort key: most progress, least damage, then ascending car id."""
    return (-rc.progress, rc.damage, rc.cid)


def ranked(race):
    """Return every race car ordered by the canonical ranking key."""
    return sorted(race.cars, key=order_key)


def top_k(race, k):
    """Return at most k leading cars, k clamped into the field size."""
    board = ranked(race)
    limit = k
    if limit > len(board):
        limit = len(board)
    if limit < 1:
        limit = 1
    return board[:limit]


def leader_pair(race):
    """Return (car_id, progress) for the race leader or (None, 0)."""
    board = ranked(race)
    if not board:
        return None, 0
    first = board[0]
    return first.cid, first.progress


def format_board(board):
    """Render ranked cars as colon separated triples."""
    parts = []
    for rc in board:
        parts.append("%s:%d:%d" % (rc.cid, rc.progress, rc.damage))
    return " ".join(parts)
