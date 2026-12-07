"""Aggregate statistics and canonical output formatting."""


def mean_score(total, count):
    """Return an integer floor mean, using zero for an empty pool."""
    if count <= 0:
        return 0
    return total // count


def video_rollup(video):
    """Compute total score, candidate count, and integer mean for a video."""
    total = video.total_score()
    count = video.count()
    return total, count, mean_score(total, count)


def format_registered(video):
    """Render a successful REGISTER result."""
    return ["OK REGISTERED {} {} 0".format(video.video_id, video.duration)]


def format_added(video, segment):
    """Render a successful ADD result with the new pool size."""
    return ["OK ADDED {} {} {}".format(video.video_id, segment.sid, video.count())]


def format_updated(video, segment):
    """Render a successful UPDATE result."""
    return ["OK UPDATED {} {} {}".format(video.video_id, segment.sid, segment.score)]


def format_removed(video, sid):
    """Render a successful REMOVE result with the remaining pool size."""
    return ["OK REMOVED {} {} {}".format(video.video_id, sid, video.count())]


def format_rollback(steps, registry):
    """Render restored aggregate counts after a rollback."""
    return [
        "OK ROLLBACK {} {} {}".format(
            steps, registry.video_count(), registry.segment_count()
        )
    ]


def format_reel(video, selected, used):
    """Render the chronological reel summary and selected segment ids."""
    total = 0
    for segment in selected:
        total += segment.score
    head = "REEL {} {} {} {}".format(video.video_id, used, total, len(selected))
    return [" ".join([head] + [segment.sid for segment in selected])]


def format_leaderboard(rows):
    """Render ranked aggregate rows, or the empty-result sentinel."""
    if not rows:
        return ["OK EMPTY"]
    lines = []
    rank = 1
    for video, total, count in rows:
        average = mean_score(total, count)
        lines.append(
            "RANK {} {} {} {} {} {}".format(
                rank, video.video_id, total, count, video.duration, average
            )
        )
        rank += 1
    return lines
