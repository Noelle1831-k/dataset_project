"""Predicate filtering, multi-key sorting and top-K leaderboards."""


def rank_key(env):
    """Sort key: highest utilisation first, then ascending identifier."""
    return (-env.util_bps(), env.ident)


def within_window(env, min_bps, max_bps):
    """True when the envelope utilisation sits inside the inclusive window."""
    util = env.util_bps()
    return min_bps <= util <= max_bps


def filter_envelopes(envelopes, mode, min_bps, max_bps):
    """Select envelopes by status and utilisation window, then rank them."""
    picked = []
    for env in envelopes:
        if not env.matches(mode):
            continue
        if not within_window(env, min_bps, max_bps):
            continue
        picked.append(env)
    return sorted(picked, key=rank_key)


def top_k(envelopes, k):
    """Return the k highest-utilisation envelopes with stable tie-breaking."""
    ranked = sorted(envelopes, key=rank_key)
    if k <= 0:
        return []
    return ranked[:k]


def count_over(envelopes):
    """Count envelopes whose spending exceeds the limit."""
    total = 0
    for env in envelopes:
        if env.spent > env.limit:
            total += 1
    return total
