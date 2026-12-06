"""Multi-key deterministic ordering and top-K truncation."""

import store as S


def sort_key(mon, mode):
    """Ascending key whose numeric components are negated for descending order."""
    if mode == "threat":
        return (-S.threat_score(mon), mon.mid)
    if mode == "reward":
        return (-mon.reward, mon.mid)
    if mode == "tier":
        return (-mon.tier, -mon.reward, mon.mid)
    if mode == "name":
        return (mon.name, mon.mid)
    return (mon.mid,)


def order(records, mode):
    """Total ordering with an explicit id tie-break on every mode."""
    keyed = []
    for mon in records:
        keyed.append((sort_key(mon, mode), mon))
    keyed.sort(key=lambda pair: pair[0])
    result = []
    for pair in keyed:
        result.append(pair[1])
    return result


def top(records, mode, limit):
    """Convenience top-K slice used by analytics highlights."""
    ordered = order(records, mode)
    if limit <= 0 or limit > len(ordered):
        return ordered
    return ordered[:limit]
