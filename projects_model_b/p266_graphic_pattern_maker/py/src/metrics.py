"""Integer statistical rollups and canonical output formatters."""
from domain import HIGH_SCORE, LOW_OPACITY


def _mean(values):
    """Compute a non-negative floor mean, or zero for an empty sample."""
    total = 0
    for value in values:
        total += value
    return total // len(values) if values else 0


def _median(values):
    """Compute the lower-middle integer median without float conversion."""
    ordered = sorted(values)
    if not ordered:
        return 0
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def _p90(values):
    """Compute the nearest-rank 90th percentile using integer indices."""
    ordered = sorted(values)
    if not ordered:
        return 0
    index = (9 * len(ordered) + 9) // 10 - 1
    return ordered[max(0, index)]


def report_lines(patterns):
    """Render the three-line portfolio report for active patterns."""
    total = len(patterns)
    if total == 0:
        body = "scale_mean=0 scale_median=0 opacity_mean=0 opacity_p90=0 score_mean=0 high_impact=0 low_opacity=0"
        return ["REPORT total=0", "REPORT " + body, "REPORT top_motif=none"]
    scales = [p.scale for p in patterns]
    opacities = [p.opacity for p in patterns]
    scores = [p.score for p in patterns]
    high = sum(1 for p in patterns if p.score >= HIGH_SCORE)
    low = sum(1 for p in patterns if p.opacity < LOW_OPACITY)
    motifs = {}
    for pattern in patterns:
        motifs[pattern.motif] = motifs.get(pattern.motif, 0) + 1
    top_motif = min(motifs, key=lambda name: (-motifs[name], name))
    body = (f"scale_mean={_mean(scales)} scale_median={_median(scales)} "
            f"opacity_mean={_mean(opacities)} opacity_p90={_p90(opacities)} "
            f"score_mean={_mean(scores)} high_impact={high} low_opacity={low}")
    return [f"REPORT total={total}", "REPORT " + body, f"REPORT top_motif={top_motif}"]


def render_item(pattern):
    """Render one canonical filtered layer record."""
    return (f"ITEM id={pattern.pid} motif={pattern.motif} scale={pattern.scale} "
            f"rotation={pattern.rotation} opacity={pattern.opacity} blend={pattern.blend} "
            f"tiles={pattern.tiles} rev={pattern.rev} score={pattern.score}")
