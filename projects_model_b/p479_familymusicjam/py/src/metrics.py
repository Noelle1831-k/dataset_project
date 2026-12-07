"""Integer statistical rollups and canonical line formatters."""


def bars_values(tracks):
    """Ascending bars column used by the median rollup."""
    vals = []
    for track in tracks:
        vals.append(track.bars)
    vals.sort()
    return vals


def tempo_values(tracks):
    """Ascending tempo column used by the percentile rollup."""
    vals = []
    for track in tracks:
        vals.append(track.tempo)
    vals.sort()
    return vals


def mean_score(tracks):
    """Floor-average of the integer harmony scores."""
    total = 0
    for track in tracks:
        total += track.score()
    if not tracks:
        return 0
    return total // len(tracks)


def median_bars(vals):
    """Lower median of an already ascending bars column."""
    if not vals:
        return 0
    return vals[(len(vals) - 1) // 2]


def p90_tempo(vals):
    """Nearest-rank 90th percentile of an ascending tempo column."""
    if not vals:
        return 0
    index = (9 * len(vals) + 9) // 10 - 1
    if index < 0:
        index = 0
    if index >= len(vals):
        index = len(vals) - 1
    return vals[index]


def outlier_count(tracks, mean):
    """Tracks whose score is less than half the mean or more than twice it."""
    count = 0
    for track in tracks:
        score = track.score()
        if score * 2 < mean or score > mean * 2:
            count += 1
    return count


def harmony_bps(tracks):
    """Basis points of tracks whose tempo sits in the 60..120 bpm window."""
    if not tracks:
        return 0
    in_window = 0
    for track in tracks:
        if track.in_harmony_window():
            in_window += 1
    return (in_window * 10000) // len(tracks)


def render_row(track):
    """Canonical FILTER body line."""
    return "ROW id=%s instrument=%s tempo=%d bars=%d level=%d score=%d" % (
        track.tid, track.instrument, track.tempo, track.bars, track.level, track.score()
    )


def render_rows(tracks):
    """One ROW line per track, in the order supplied."""
    lines = []
    for track in tracks:
        lines.append(render_row(track))
    return lines


def render_track(track):
    """Canonical INSPECT line, including the family member."""
    return "TRACK id=%s member=%s instrument=%s tempo=%d bars=%d level=%d score=%d" % (
        track.tid, track.member, track.instrument, track.tempo, track.bars,
        track.level, track.score()
    )


def render_rank(rank, track):
    """One leaderboard RANK line."""
    return "RANK %d %s score=%d" % (rank, track.tid, track.score())


def render_report(registry, journal):
    """Roll the whole registry up into one REPORT line."""
    tracks = registry.all_tracks()
    if not tracks:
        return [], "EMPTY"
    mean = mean_score(tracks)
    line = (
        "REPORT count=%d mean=%d median_bars=%d p90_tempo=%d outliers=%d "
        "harmony=%d instruments=%d journal=%d revisions=%d"
        % (
            len(tracks), mean, median_bars(bars_values(tracks)),
            p90_tempo(tempo_values(tracks)), outlier_count(tracks, mean),
            harmony_bps(tracks), registry.distinct_instruments(),
            journal.depth(), journal.revisions(),
        )
    )
    return [line], None


def render_filter(rows):
    """FILTER header plus the canonical ROW body."""
    lines = ["FILTER count=%d" % len(rows)]
    for line in render_rows(rows):
        lines.append(line)
    return lines


def render_leaderboard(rows):
    """LEADERBOARD header plus numbered RANK lines."""
    lines = ["LEADERBOARD count=%d" % len(rows)]
    rank = 1
    for track in rows:
        lines.append(render_rank(rank, track))
        rank += 1
    return lines
