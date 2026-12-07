"""Deterministic multi-key sorting and top-K ranking of correct pieces."""


def correct_ids(board):
    """Collect ids of all currently correct pieces in ascending order."""
    ids = []
    for piece in board.pieces:
        if piece.is_correct():
            ids.append(piece.pid)
    return ids


def rank_desc(ids, limit):
    """Sort ids descending by numeric value and keep at most `limit`."""
    ordered = sorted(ids, key=lambda value: -value)
    if limit <= 0:
        return []
    if len(ordered) <= limit:
        return ordered
    return ordered[:limit]


def best_id(board):
    """Highest-id correct piece, or 0 when nothing is correct."""
    candidates = correct_ids(board)
    best = 0
    for pid in candidates:
        if pid > best:
            best = pid
    return best


def rank_key(piece, home_index):
    """Composite sort key: correctness, then home distance, then id."""
    correct_rank = 0 if piece.is_correct() else 1
    if piece.placed < 0:
        distance = 1 << 20
    else:
        distance = abs(piece.placed - home_index)
    return (correct_rank, distance, piece.pid)


def ordered_pieces(board):
    """Full board ordering under the composite deterministic key."""
    scored = []
    for piece in board.pieces:
        home = piece.home_r * board.cols + piece.home_c
        scored.append((rank_key(piece, home), piece.pid))
    scored.sort()
    return [pid for _, pid in scored]


def top_k_by_rotation(board, limit):
    """Rank pieces by rotation value ascending, ties broken by id."""
    candidates = []
    for piece in board.pieces:
        if piece.placed < 0:
            continue
        candidates.append((piece.rot, piece.pid))
    candidates.sort()
    kept = []
    for rot, pid in candidates:
        if len(kept) >= limit:
            break
        kept.append(pid)
    return kept
