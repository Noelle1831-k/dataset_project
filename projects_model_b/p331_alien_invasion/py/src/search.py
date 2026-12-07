"""Contact predicates, stable threat ordering and top-K selection."""


def scan_contacts(registry, sector=None, kind=None, status=None,
                  min_power=0, max_power=999):
    """Collect every contact satisfying the optional predicates."""
    chosen = []
    for alien in registry.items:
        if sector is not None and alien.sector != sector:
            continue
        if kind is not None and alien.kind != kind:
            continue
        if status is not None and alien.status != status:
            continue
        if alien.power < min_power or alien.power > max_power:
            continue
        chosen.append(alien)
    return chosen


def threat_order(contacts):
    """Sort strongest first, breaking equal power by ascending identity."""
    return sorted(contacts, key=lambda alien: (-alien.power, alien.ident))


def top_threats(registry, sector=None, kind=None, status=None,
                min_power=0, max_power=999, top=10):
    """Return matched count and the selected stable leaderboard slice."""
    matched = scan_contacts(registry, sector, kind, status, min_power, max_power)
    ordered = threat_order(matched)
    return len(matched), ordered[:top]
