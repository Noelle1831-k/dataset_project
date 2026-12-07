"""Integer statistical rollups and canonical line formatters."""
from domain import ALERT_BYTES, ROOT, depth_of


def compute_report(registry):
    """Compute the REPORT aggregate block using floor integer arithmetic."""
    items = registry.entries()
    total_bytes = registry.total_bytes()
    total_files = registry.total_files()
    count = len(items)
    mean = 0 if count == 0 else total_bytes // count
    if count == 0:
        median = 0
        max_id, max_bytes = "-", 0
    else:
        sizes = sorted(f.size for f in items)
        median = sizes[(count - 1) // 2]
        top = sorted(items, key=lambda f: (-f.size, f.fid))[0]
        max_id, max_bytes = top.fid, top.size
    big = sum(1 for f in items if f.size >= ALERT_BYTES)
    return (count, total_bytes, total_files, mean, median, max_id, max_bytes, big)


def render_filter(rows, registry):
    """Render FILTER header plus one F line per match."""
    lines = ["OK FILTER matched=%d" % len(rows)]
    for folder in rows:
        lines.append("F id=%s size=%d files=%d parent=%s"
                     % (folder.fid, folder.size, folder.files,
                        registry.render_parent(folder)))
    return lines


def render_leaderboard(ranked, limit):
    """Render LEADERBOARD header plus ranked L lines."""
    lines = ["OK LEADERBOARD k=%d returned=%d" % (limit, len(ranked))]
    for rank, folder, share in ranked:
        lines.append("L rank=%d id=%s size=%d files=%d share_bp=%d"
                     % (rank, folder.fid, folder.size, folder.files, share))
    return lines


def render_report(registry):
    """Render the single-line REPORT projection."""
    count, total, files, mean, median, max_id, max_bytes, big = compute_report(registry)
    return ["OK REPORT count=%d bytes=%d files=%d mean_bytes=%d median_bytes=%d "
            "max_id=%s max_bytes=%d big=%d"
            % (count, total, files, mean, median, max_id, max_bytes, big)]


def render_inspect(folder, registry):
    """Render INSPECT with direct-child counts and ancestor depth."""
    kids, child_bytes = registry.child_stats(folder.fid)
    depth = depth_of(registry.lookup, folder.parent)
    return ["OK INSPECT id=%s size=%d files=%d parent=%s children=%d "
            "child_bytes=%d depth=%d"
            % (folder.fid, folder.size, folder.files, folder.parent,
               kids, child_bytes, depth)]
