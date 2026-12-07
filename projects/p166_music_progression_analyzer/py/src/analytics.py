"""Harmonic metric computation and global aggregate reporting."""

from query import chord_rows, chord_tension, interval_pattern


def compute_metrics(track):
    """Return (distinct, motion, tension, cadence, complexity) integers."""
    chords = track.chords
    distinct = len(set(pc for pc, _qual in chords))
    motion = 0
    for i in range(len(chords) - 1):
        pos_a = (chords[i][0] * 7) % 12
        pos_b = (chords[i + 1][0] * 7) % 12
        step = pos_b - pos_a
        if step < 0:
            step = -step
        if step > 6:
            step = 12 - step
        motion += step
    tension = 0
    for pc, qual in chords:
        tension += chord_tension(pc, qual, track.root, track.mode)
    cadence = 0
    for i in range(len(chords) - 1):
        delta = (chords[i + 1][0] - chords[i][0] + 12) % 12
        if delta == 5 and chords[i + 1][0] == track.root:
            cadence += 1
    complexity = len(chords) * 3 + distinct * 2 + motion + tension * 2 + cadence * 5
    return (distinct, motion, tension, cadence, complexity)


def analyze_track(track):
    """Render the full per-track report."""
    distinct, motion, tension, cadence, complexity = compute_metrics(track)
    lines = ["TRACK %s %s %s %d %d" % (track.tid, _key_name(track), track.mode, track.tempo, track.length())]
    lines.append("METRICS %d %d %d %d %d" % (distinct, motion, tension, cadence, complexity))
    lines.extend(chord_rows(track))
    count, first, second = interval_pattern(track.chords)
    lines.append("PATTERN %d %d-%d" % (count, first, second))
    lines.append("END")
    return lines


def _key_name(track):
    from parser import note_name

    return note_name(track.root)


def analyze_all(store):
    """Render global statistics over every stored track."""
    tracks = store.all_tracks()
    qual_counts = [0] * 7
    root_counts = [0] * 12
    total_chords = 0
    total_tension = 0
    total_complexity = 0
    root_set = set()
    scores = []
    for track in tracks:
        for pc, qual in track.chords:
            qual_counts[qual] += 1
            root_counts[pc] += 1
            root_set.add(pc)
            total_chords += 1
            total_tension += chord_tension(pc, qual, track.root, track.mode)
        metrics = compute_metrics(track)
        total_complexity += metrics[4]
        scores.append(metrics[4])
    if tracks:
        mean = total_complexity // len(tracks)
        scores.sort()
        median = scores[(len(scores) - 1) // 2]
    else:
        mean = 0
        median = 0
    lines = ["STATS %d %d %d %d %d %d" % (len(tracks), total_chords, mean, median, len(root_set), total_tension)]
    lines.append("QUAL " + " ".join(str(value) for value in qual_counts))
    lines.append("ROOT " + " ".join(str(value) for value in root_counts))
    lines.append("END")
    return lines
