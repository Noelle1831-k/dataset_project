"""Predicate filters, ordered scans and multi-key top-K selection."""


def damage_predicate(min_damage):
    """Build a predicate enforcing the inclusive damage floor."""

    def keep(hero):
        return hero.total_damage >= min_damage

    return keep


def filter_heroes(heroes, predicate):
    """Scan a hero sequence and keep only matching entries."""
    selected = []
    for hero in heroes:
        if predicate(hero):
            selected.append(hero)
    return selected


def rank_key(hero):
    """Sort key: total damage desc, power desc, then hid ascending."""
    return (-hero.total_damage, -hero.power, hero.hid)


def top_heroes(registry, limit, min_damage):
    """Filter the roster, order it canonically and truncate to the top K."""
    candidates = filter_heroes(registry.all_heroes(), damage_predicate(min_damage))
    candidates.sort(key=rank_key)
    if len(candidates) > limit:
        return candidates[:limit]
    return candidates
