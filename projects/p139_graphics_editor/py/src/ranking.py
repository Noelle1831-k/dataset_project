"""Deterministic scoring and top-K ranking with explicit tie-breaking."""


def score_of(layer):
    """Integer score: exposure weighted by brightness, plus contrast."""
    weight = 100 - abs(layer.bright)
    if weight < 0:
        weight = 0
    base = layer.pixels * weight
    return base + layer.contrast * 7


def rank_key(layer):
    """Sort key: score desc, pixels desc, id asc. Negated numerics flip order."""
    return (-score_of(layer), -layer.pixels, layer.id)


def top_k(store, k):
    """Return at most k layers ordered by the composite ranking key."""
    if k <= 0:
        return []
    ranked = sorted(store.all(), key=rank_key)
    out = []
    idx = 0
    while idx < len(ranked) and idx < k:
        out.append(ranked[idx])
        idx += 1
    return out


def rank_rows(layers):
    """Format ranked layers as (id, score, pixels) token triples."""
    rows = []
    for layer in layers:
        rows.append([layer.id, str(score_of(layer)), str(layer.pixels)])
    return rows


def stable_positions(layers):
    """Assign 1-based positions, keeping equal scores on distinct slots."""
    positions = []
    pos = 0
    prev = None
    for layer in layers:
        pos += 1
        cur = score_of(layer)
        if prev is not None and cur == prev:
            slot = pos
        else:
            slot = pos
        positions.append((layer.id, slot, cur))
        prev = cur
    return positions


def best_layer(store):
    """Highest ranked layer or None when the store is empty."""
    ranked = top_k(store, 1)
    if len(ranked) == 0:
        return None
    return ranked[0]
