"""Deterministic multi-key province ranking."""
from store import TERRAINS


def sort_key(province):
    """Primary descending score, secondary ascending numeric id."""
    return (-province.score(), province.pid)


def ranked_provinces(state):
    """Return every province ordered by the canonical ranking key."""
    return sorted(state.provinces, key=sort_key)


def rank_command(state, k):
    """Render the top-k ranking, clamping k to the province count."""
    if not state.n:
        return "ERR STATE"
    if k < 1:
        return "ERR ARG"
    limit = k if k <= state.n else state.n
    lines = []
    ordered = ranked_provinces(state)
    for province in ordered[:limit]:
        lines.append("RANK {} {} {}".format(
            province.pid, province.score(), province.owner))
    return "\n".join(lines) if lines else "ERR ARG"


def best_province(state):
    """Return the highest-ranked province or None for an empty world."""
    if not state.provinces:
        return None
    return ranked_provinces(state)[0]


def terrain_bonus(province):
    """Expose the province terrain label for diagnostics and summaries."""
    return TERRAINS[province.terrain]
