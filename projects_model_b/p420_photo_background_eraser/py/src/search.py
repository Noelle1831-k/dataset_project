"""State predicates, multi-key ranking, and top-K selection."""

from domain import coverage_bp, erased_count, state_of


def state_matches(image, wanted):
    """True when the image satisfies an optional public state filter."""
    return wanted == "all" or state_of(image) == wanted


def ranked(images, metric):
    """Rank images with total, deterministic tie-break keys."""
    if metric == "coverage":
        return sorted(
            images, key=lambda image: (-coverage_bp(image), -erased_count(image), image.image_id)
        )
    if metric == "erased":
        return sorted(
            images, key=lambda image: (-erased_count(image), -coverage_bp(image), image.image_id)
        )
    return sorted(images, key=lambda image: (image.image_id,))


def leaderboard(registry, state, metric, top):
    """Filter, rank, and cut a leaderboard without mutating the registry."""
    matched = [image for image in registry.all() if state_matches(image, state)]
    ordered = ranked(matched, metric)
    return len(matched), ordered[:top]
