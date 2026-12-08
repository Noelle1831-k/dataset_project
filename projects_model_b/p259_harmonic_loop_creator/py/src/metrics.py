"""Statistical rollups and canonical report rendering."""
from domain import DENSE, QUALITIES, STABLE, is_dense, loop_score, quality_counts


def format_tenths(value):
    """Render a scaled-by-ten integer as a one-decimal quantity."""
    return "{}.{}".format(value // 10, value % 10)


def compute_stats(loop):
    """Calculate exact integer-derived chord statistics for a loop."""
    beats = sorted(chord["beats"] for chord in loop["chords"].values())
    count = len(beats)
    total = sum(beats)
    mean_x10 = total * 10 // count
    middle = count // 2
    if count % 2 == 1:
        median_x10 = beats[middle] * 10
    else:
        median_x10 = (beats[middle - 1] + beats[middle]) * 5
    rank = (9 * count + 9) // 10
    p90_x10 = beats[rank - 1] * 10
    return {
        "count": count,
        "total": total,
        "mean_x10": mean_x10,
        "median_x10": median_x10,
        "p90_x10": p90_x10,
        "score": loop_score(loop),
        "status": DENSE if is_dense(loop) else STABLE,
        "qualities": quality_counts(loop),
    }


def report_line(loop):
    """Format one complete report row from computed metrics."""
    stats = compute_stats(loop)
    histogram = ",".join(
        "{}:{}".format(quality, stats["qualities"][quality]) for quality in QUALITIES
    )
    return (
        "REPORT id={} tempo={} key={} chords={} beats={} mean={} median={} p90={} "
        "score={} status={} qualities={}"
    ).format(
        loop["id"], loop["tempo"], loop["key"], stats["count"], stats["total"],
        format_tenths(stats["mean_x10"]), format_tenths(stats["median_x10"]),
        format_tenths(stats["p90_x10"]), stats["score"], stats["status"], histogram
    )
