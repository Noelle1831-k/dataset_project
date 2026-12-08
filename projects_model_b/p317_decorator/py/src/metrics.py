"""Integer metric rollups and canonical report formatting."""
from search import top_placements


def density(coverage):
    """Classify basis-point coverage into the shared density bands."""
    if coverage >= 10000:
        return "SATURATED"
    if coverage >= 5000:
        return "DENSE"
    if coverage >= 1000:
        return "NORMAL"
    if coverage > 0:
        return "SPARSE"
    return "EMPTY"


def total_bps(placements):
    """Sum of basis-point scaled placement areas."""
    total = 0
    for placement in placements:
        total += placement.area_bps()
    return total


def mean_bps(values):
    """Floor integer mean; empty input yields zero."""
    if not values:
        return 0
    return sum(values) // len(values)


def median_bps(values):
    """Exact integer median with floor midpoint for even counts."""
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def outliers(values, mean):
    """Count placements strictly above three times the mean area."""
    total = 0
    for value in values:
        if value > mean * 3:
            total += 1
    return total


def render_motif(motif):
    """Canonical one-line motif record for FILTER output."""
    return (f"MOTIF id={motif.ident} kind={motif.kind} w={motif.width} "
            f"h={motif.height} ink={motif.ink} area={motif.area()}")


def report_lines(panel, top_k):
    """Build the panel report header plus bounded leaderboard rows."""
    values = [placement.area_bps() for placement in panel.placements]
    total = total_bps(panel.placements)
    coverage = total // panel.area()
    mean = mean_bps(values)
    ranked = top_placements(panel.placements, top_k)
    lines = [
        f"OK REPORT panel={panel.name} w={panel.width} h={panel.height} "
        f"placements={len(values)} area_bps={total} coverage_bps={coverage} "
        f"density={density(coverage)} mean_area_bps={mean} "
        f"median_area_bps={median_bps(values)} "
        f"outliers={outliers(values, mean)} top_n={len(ranked)}"
    ]
    for rank, placement in enumerate(ranked, 1):
        share = placement.area_bps() * 10000 // total if total else 0
        lines.append(f"TOP rank={rank} slot={placement.slot} "
                     f"motif={placement.motif} area_bps={placement.area_bps()} "
                     f"share_bps={share}")
    return lines
