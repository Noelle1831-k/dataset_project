"""Statistical rollups, metric extraction, and canonical line formatting."""

from domain import energy


def metric_value(track, metric):
    """Resolve one of the four supported leaderboard metrics."""
    if metric == "bpm":
        return track.bpm
    if metric == "gain":
        return track.gain
    if metric == "beats":
        return track.beats
    return energy(track)


def energy_values(tracks):
    return [energy(track) for track in tracks]


def summary_line(tracks):
    """Build the mean/median/max energy summary for all active tracks."""
    values = sorted(energy_values(tracks))
    count = len(values)
    total = sum(values)
    mean = total // count
    middle = count // 2
    median = values[middle] if count % 2 else (values[middle - 1] + values[middle]) // 2
    maximum = values[-1]
    return "SUMMARY count=%d mean=%d median=%d max=%d" % (count, mean, median, maximum)


def format_track(track):
    return "TRACK id=%s bpm=%d gain=%d beats=%d energy=%d" % (
        track.track_id, track.bpm, track.gain, track.beats, energy(track))


def format_load(track):
    return "OK LOAD id=%s bpm=%d gain=%d beats=%d energy=%d" % (
        track.track_id, track.bpm, track.gain, track.beats, energy(track))


def format_update(track):
    return "OK UPDATE id=%s bpm=%d gain=%d beats=%d energy=%d" % (
        track.track_id, track.bpm, track.gain, track.beats, energy(track))


def format_blend(track):
    return "OK BLEND id=%s bpm=%d gain=%d beats=%d energy=%d" % (
        track.track_id, track.bpm, track.gain, track.beats, energy(track))


def format_rank(position, track, value):
    return "RANK %d id=%s value=%d" % (position, track.track_id, value)
