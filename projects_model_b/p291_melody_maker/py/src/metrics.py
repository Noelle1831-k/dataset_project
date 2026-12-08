"""Integer metric rollups and canonical report rendering."""
from domain import pitch_bounds, track_beats, track_velocity


def summarize(track):
    """Compute all report statistics without floating point."""
    notes = len(track.notes)
    beats = track_beats(track)
    low, high = pitch_bounds(track)
    if notes == 0:
        return {"notes": 0, "beats": beats, "avgdur_bp": 0, "low": -1,
                "high": -1, "range": 0, "velavg": 0, "density_bp": 0}
    avgdur = beats * 10000 // notes
    velavg = track_velocity(track) // notes
    density = notes * 10000 // beats
    return {"notes": notes, "beats": beats, "avgdur_bp": avgdur,
            "low": low, "high": high, "range": high - low,
            "velavg": velavg, "density_bp": density}


def report(track):
    """Render one stable, key-ordered report line."""
    stats = summarize(track)
    return ("OK REPORT id={} style={} instrument={} tempo={} notes={} beats={} "
            "avgdur_bp={} low={} high={} range={} velavg={} density_bp={}").format(
        track.ident, track.style, track.instrument, track.tempo,
        stats["notes"], stats["beats"], stats["avgdur_bp"], stats["low"],
        stats["high"], stats["range"], stats["velavg"], stats["density_bp"])


def collection_rollup(registry):
    """Return corpus-wide integer counters for diagnostics."""
    tracks = registry.ordered()
    stats = {"tracks": len(tracks), "notes": registry.note_total(),
             "beats": registry.beat_total(), "styles": registry.style_counts()}
    if tracks:
        stats["mean_notes_bp"] = stats["notes"] * 10000 // len(tracks)
    else:
        stats["mean_notes_bp"] = 0
    return stats
