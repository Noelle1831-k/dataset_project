"""Pure computation helpers (no mutation of vault state)."""

MIN_SIZE = 0
MAX_SIZE = 1000000000
MAX_ITEMS = 2000000000
MOD_CHECKSUM = 1000003


def valid_int(text):
    """Strict non-negative integer parse; returns None on garbage."""
    if not text:
        return None
    if text[0] == "+":
        text = text[1:]
    if not text:
        return None
    for ch in text:
        if ch < "0" or ch > "9":
            return None
    return int(text)


def stored_bytes(logical, ratio):
    """Compressed payload size; ratio is a percent in 0..100."""
    return (logical * (100 - ratio)) // 100


def savings_of(logical, stored):
    if logical <= stored:
        return 0
    return logical - stored


def restore_cost(snaps, sid):
    """Chain-aware restore size for 1-based snapshot index sid."""
    if sid < 1 or sid > len(snaps):
        return None
    idx = sid - 1
    cost = snaps[idx].logical
    cursor = idx - 1
    while cursor >= 0:
        prev = snaps[cursor]
        if prev.kind == "incr":
            cost += prev.stored
            cursor -= 1
            continue
        break
    return cost


def checksum(cost, logical):
    return (cost * 31 + logical) % MOD_CHECKSUM


def rank_best(volumes):
    """Pick volume with the largest total savings; ties -> smallest numeric id."""
    best = None
    best_val = None
    for v in volumes:
        val = v.savings()
        if best is None:
            best = v
            best_val = val
            continue
        if val > best_val:
            best = v
            best_val = val
        elif val == best_val:
            if int(v.vid[1:]) < int(best.vid[1:]):
                best = v
    return best


def limit_clamp(limit):
    if limit < 1:
        return None
    if limit > 50:
        return 50
    return limit


def compression_gain(size, ratio):
    """Estimated bytes saved if a whole volume were compressed once (can be negative)."""
    full = size
    packed = stored_bytes(size, ratio)
    return full - packed
