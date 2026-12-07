"""Deterministic multi-key ranking and top-K selection."""


def score_of(tile):
    """Integer salience score, always non-negative."""
    area = tile.w * tile.h
    return (area * (tile.tone + 1)) // 256


def rank_key(tile):
    """Descending area, descending tone, ascending id."""
    return (-(tile.w * tile.h), -tile.tone, tile.tid)


def ranked(state):
    """All tiles ordered by the canonical ranking key."""
    tiles = state.all_tiles()
    tiles.sort(key=rank_key)
    return tiles


def top_k(state, k):
    """First k tiles of the ranking, or fewer when the layout is small."""
    ordered = ranked(state)
    if k <= 0:
        return []
    if k >= len(ordered):
        return ordered
    return ordered[:k]


def render_rank(state, k):
    """RANK output: header line then position/id/area/score records."""
    chosen = top_k(state, k)
    lines = ["RANK %d" % len(chosen)]
    pos = 1
    for tile in chosen:
        lines.append("%d %s %d %d" % (pos, tile.tid, tile.w * tile.h, score_of(tile)))
        pos += 1
    return lines


def best_by_tone(state):
    """Tile with the largest tone, breaking ties by id ascending."""
    best = None
    for tile in state.all_tiles():
        if best is None:
            best = tile
            continue
        if tile.tone > best.tone:
            best = tile
        elif tile.tone == best.tone and tile.tid < best.tid:
            best = tile
    return best
