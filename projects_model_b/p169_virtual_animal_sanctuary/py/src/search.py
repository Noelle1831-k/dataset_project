"""Predicate filtering, range scans and top-K leaderboard selection."""

from domain import ACTIVE, RELEASED


def matches(animal, args):
    """Evaluate the conjunction of every supplied filter predicate."""
    if "species" in args and animal.species != args["species"]:
        return False
    if "habitat" in args and animal.habitat != args["habitat"]:
        return False
    if "status" in args and animal.status != args["status"]:
        return False
    if "min_wellness" in args and animal.wellness < args["min_wellness"]:
        return False
    return True


def filter_residents(registry, args):
    """Collect matching residents and emit them in canonical id order."""
    selected = [animal for animal in registry.all() if matches(animal, args)]
    selected.sort(key=lambda animal: animal.ident)
    return selected


def rank_residents(registry, top):
    """Rank by score descending with identifier ascending as the tie-breaker."""
    ranked = sorted(registry.all(), key=lambda animal: (-animal.score(), animal.ident))
    if top < len(ranked):
        ranked = ranked[:top]
    return ranked


def status_tokens():
    """Expose the accepted status keywords for the router."""
    return (ACTIVE, RELEASED)
