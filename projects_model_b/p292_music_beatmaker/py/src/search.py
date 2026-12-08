"""Predicate filtering, range scans and deterministic top-K ranking."""

from lexer import InputError, as_choice, as_int

FILTER_SOUNDS = ("all", "kick", "snare", "hat", "clap", "tom")
METRICS = ("hits", "density", "velocity", "energy")


def _score(pattern, metric, config):
    if metric == "hits":
        return pattern.hits()
    if metric == "density":
        return pattern.density()
    if metric == "velocity":
        return pattern.avg_velocity()
    if metric == "energy":
        return pattern.energy(config)
    raise InputError("BAD_CHOICE", "invalid metric")


def rank_patterns(patterns, metric, config):
    """Sort by descending metric, then ascending id for stable ties."""
    return sorted(patterns, key=lambda item: (-_score(item, metric, config), item.ident))


def select_top(patterns, metric, top, config):
    """Return the first top entries of a ranked pattern list."""
    return rank_patterns(patterns, metric, config)[:top]


def filter_patterns(repo, fields, config):
    """Apply sound and hit-count predicates, then order and limit."""
    sound = as_choice(fields, "sound", FILTER_SOUNDS, default="all")
    low = as_int(fields, "min_hits", 0, 64, required=False)
    high = as_int(fields, "max_hits", 0, 64, required=False)
    order = as_choice(fields, "order", ("id",) + METRICS, default="id")
    top = as_int(fields, "top", 1, 100, required=False)
    low = 0 if low is None else low
    high = 64 if high is None else high
    if high < low:
        raise InputError("RANGE", "max_hits below min_hits")
    source = repo.all() if sound == "all" else repo.sound(sound)
    selected = [item for item in source if low <= item.hits() <= high]
    if order == "id":
        selected = sorted(selected, key=lambda item: item.ident)
    else:
        selected = rank_patterns(selected, order, config)
    return selected[:top] if top is not None else selected


def render_filter_row(pattern, config):
    """Render one canonical filter/leaderboard row."""
    return "PATTERN id={} sound={} steps={} hits={} density={} velocity={} energy={}".format(
        pattern.ident, pattern.sound, pattern.steps, pattern.hits(),
        pattern.density(), pattern.avg_velocity(), pattern.energy(config),
    )
