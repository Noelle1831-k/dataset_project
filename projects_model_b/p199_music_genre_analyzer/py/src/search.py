"""Predicate filtering, stable multi-key ordering, and top-K selection."""
SORT_FIELDS = ("id", "confidence", "energy", "tempo")


def _matches(track, spec):
    """Apply inclusive range predicates and an exact genre predicate."""
    if "genre" in spec and track.genre != spec["genre"]:
        return False
    if track.confidence < spec.get("min_confidence", 0):
        return False
    if track.confidence > spec.get("max_confidence", 10000):
        return False
    if track.energy < spec.get("min_energy", 0):
        return False
    if track.energy > spec.get("max_energy", 100):
        return False
    if "max_tempo" in spec and track.tempo > spec["max_tempo"]:
        return False
    return True


def _primary(track, field):
    """Extract the selected ordering value."""
    if field == "id":
        return track.ident
    return getattr(track, field)


def _order(tracks, field, direction):
    """Sort by field, retaining id-ascending order for equal primary keys."""
    if field == "id":
        return sorted(tracks, key=lambda item: item.ident, reverse=direction == "desc")
    base = sorted(tracks, key=lambda item: item.ident)
    return sorted(base, key=lambda item: _primary(item, field), reverse=direction == "desc")


def filter_tracks(tracks, spec, sort_field="id", direction="asc", limit=None):
    """Return all matches, ordered and optionally truncated."""
    matched = [track for track in tracks if _matches(track, spec)]
    ordered = _order(matched, sort_field, direction)
    return ordered[:limit] if limit is not None else ordered


def leaderboard(tracks, metric="confidence", genre=None, limit=5):
    """Rank tracks descending by a metric; equal metrics tie by id."""
    eligible = [track for track in tracks if genre is None or track.genre == genre]
    ordered = sorted(sorted(eligible, key=lambda item: item.ident),
                     key=lambda item: getattr(item, metric), reverse=True)
    return eligible, ordered[:limit]
