"""Integer-only statistical rollups and canonical report rendering."""
from domain import first_empty

def scaled_mean(blocks):
    """Mean area in hundredths, using non-negative integer floor division."""
    if not blocks:
        return 0
    total = 0
    for block in blocks:
        total += block.area
    return total * 100 // len(blocks)

def scaled_median(blocks):
    """Median area in hundredths; exact for even counts."""
    if not blocks:
        return 0
    vals = sorted(b.area for b in blocks)
    n = len(vals)
    if n % 2 == 1:
        return vals[n // 2] * 100
    return (vals[n // 2 - 1] + vals[n // 2]) * 50

def count_outliers(blocks, mean_scaled):
    """Count areas strictly above twice the scaled mean."""
    total = 0
    for block in blocks:
        if block.area * 100 > 2 * mean_scaled:
            total += 1
    return total

def render_report(state, blocks, hint, empty):
    """Render the summary, statistics, optional hint, and block rows."""
    target = state.rows * state.cols
    coverage = state.registry.coverage()
    pct = coverage * 10000 // target if target else 0
    complete = 1 if coverage == target else 0
    total = 0
    for block in blocks:
        total += block.area
    mean = scaled_mean(blocks)
    median = scaled_median(blocks)
    outliers = count_outliers(blocks, mean)
    lines = [
        "REPORT level=%d rows=%d cols=%d target=%d coverage=%d pct_bps=%d complete=%d placed=%d removed=%d" % (
            state.level, state.rows, state.cols, target, coverage, pct, complete,
            state.registry.placed_count(), state.registry.removed_count()),
        "STAT filtered=%d area_total=%d mean_x100=%d median_x100=%d outliers=%d" % (
            len(blocks), total, mean, median, outliers),
    ]
    if hint:
        if empty is None:
            lines.append("HINT complete=1")
        else:
            lines.append("HINT row=%d col=%d kind=tri rot=0" % (empty[0], empty[1]))
    for block in blocks:
        lines.append("BLOCK id=%d kind=%s status=%s rot=%d row=%d col=%d area=%d" % (
            block.block_id, block.kind, block.status, block.rot,
            block.row, block.col, block.area))
    return lines
