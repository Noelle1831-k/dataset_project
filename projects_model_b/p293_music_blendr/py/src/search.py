"""Predicate-neutral ranking with descending value and ascending ID ties."""

from metrics import metric_value


def rank_tracks(tracks, metric, limit):
    """Return positioned tracks after a stable two-key sort."""
    ordered = sorted(
        tracks,
        key=lambda track: (-metric_value(track, metric), track.track_id),
    )
    return [(position + 1, track) for position, track in enumerate(ordered[:limit])]


def select_by_energy(tracks, minimum):
    """Filter active tracks at or above an energy threshold."""
    selected = []
    for track in tracks:
        if metric_value(track, "energy") >= minimum:
            selected.append(track)
    return selected


def select_band(tracks, metric, low, high):
    """Scan a closed metric interval, preserving repository order."""
    found = []
    for track in tracks:
        value = metric_value(track, metric)
        if value < low:
            continue
        if value > high:
            continue
        found.append(track)
    return found
