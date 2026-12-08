"""Canonical output formatters and integer statistical rollups."""
def render_clip(clip):
    """Render one clip as a stable protocol record."""
    return "CLIP id=%s duration=%d fps=%d res=%dx%d bitrate=%d quality=%d" % (
        clip.id, clip.duration, clip.fps, clip.width, clip.height, clip.bitrate, clip.quality)

def render_project(project):
    """Render one derived stitch plan."""
    return "PROJECT id=%s clips=%s mode=%s total=%d smooth=%d overlap=%d clamped=%d alerts=%s" % (
        project.id, ",".join(project.clip_ids), project.mode, project.total,
        project.smooth, project.requested, project.clamped, project.alerts)

def render_rank(rank, pid, value):
    return "RANK rank=%d project=%s value=%d" % (rank, pid, value)

def summarize(values):
    """Return exact integer mean, median, p90 and MAD-based outlier count."""
    ordered = sorted(values)
    count = len(ordered)
    if count == 0:
        return {"count": 0, "mean": 0, "median": 0, "p90": 0, "outliers": 0}
    mean = sum(ordered) // count
    median = ordered[count // 2] if count % 2 else (
        ordered[count // 2 - 1] + ordered[count // 2]) // 2
    p90 = ordered[((count - 1) * 90) // 100]
    mad = sum(abs(value - mean) for value in ordered) // count
    outliers = sum(1 for value in ordered if abs(value - mean) > 2 * mad) if mad else 0
    return {"count": count, "mean": mean, "median": median, "p90": p90, "outliers": outliers}

def render_stats(scope, metric, report):
    return "OK QUERY mode=stats scope=%s metric=%s count=%d mean=%d median=%d p90=%d outliers=%d" % (
        scope, metric, report["count"], report["mean"], report["median"],
        report["p90"], report["outliers"])
