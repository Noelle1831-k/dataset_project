"""Aggregate statistics plus SHOW and STATS report formatting."""
from query import compute_metrics, render_wave
from ranking import best_track, track_peak


def show_lines(track):
    metrics = compute_metrics(track)
    head = "TRACK %s %s %s rate=%d zoom=%d pan=%d rot=%d" % (
        track["id"],
        track["title"],
        track["style"],
        track["rate"],
        track["zoom"],
        track["pan"],
        track["rot"],
    )
    metric = (
        "METRIC count=%d peak=%d energy=%d mean=%d rms=%d zcr=%d crest=%d median=%d"
        % (
            metrics["count"],
            metrics["peak"],
            metrics["energy"],
            metrics["mean"],
            metrics["rms"],
            metrics["zcr"],
            metrics["crest"],
            metrics["median"],
        )
    )
    wave = "WAVE " + track["id"] + " " + render_wave(track)
    return [head, metric, wave]


def stats_line(store):
    count = len(store["tracks"])
    total_samples = 0
    total_energy = 0
    peak = 0
    for track in store["tracks"].values():
        total_samples += len(track["samples"])
        for value in track["samples"]:
            total_energy += value * value
        current = track_peak(track)
        if current > peak:
            peak = current
    avg_count = total_samples // count if count > 0 else 0
    best = best_track(store)
    top_id = best["id"] if best is not None else "-"
    return (
        "STATS tracks=%d samples=%d energy=%d peak=%d avg_count=%d top=%s"
        % (count, total_samples, total_energy, peak, avg_count, top_id)
    )
