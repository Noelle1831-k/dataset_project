"""Integer statistical rollups and canonical IMAGE/ROW formatters."""
from domain import ink, state_name


def metric_value(image, field):
    """Resolve a leaderboard metric without floating point."""
    if field == "w":
        return image.width
    if field == "h":
        return image.height
    if field == "rev":
        return image.revision
    return ink(image)


def render_row(image):
    """Compact deterministic projection used by FIND and RANK."""
    return "ROW id=%s w=%d h=%d rev=%d ink=%d state=%s" % (
        image.id, image.width, image.height, image.revision, ink(image),
        state_name(image))


class MetricsCalculator:
    """Compute per-document summaries and global integer statistics."""

    def __init__(self, registry):
        self.registry = registry

    def inspect(self, image):
        return ("IMAGE id=%s state=%s w=%d h=%d bg=%d bright=%d contrast=%d "
                "rot=%d filter=%s texts=%d textlen=%d shapes=%d area=%d ink=%d "
                "rev=%d hash=%d" % (
                    image.id, state_name(image), image.width, image.height,
                    image.bg, image.bright, image.contrast, image.rotation,
                    image.filter_name, image.texts, image.textlen, image.shapes,
                    image.area, ink(image), image.revision, image.checksum))

    def stats(self):
        images = self.registry.all_items()
        total = len(images)
        active = self.registry.active_items()
        total_active = len(active)
        removed = total - total_active
        widths = sorted(image.width for image in images)
        revisions = [image.revision for image in images]
        mean_w = sum(widths) // total if total else 0
        if total:
            median_w = widths[(total - 1) // 2]
            p90_w = widths[((total - 1) * 90) // 100]
            mean_rev = sum(revisions) // total
            max_rev = max(revisions)
        else:
            median_w = 0
            p90_w = 0
            mean_rev = 0
            max_rev = 0
        inks = [ink(image) for image in active]
        inksum = sum(inks)
        mean_ink = inksum // total_active if total_active else 0
        outliers = sum(1 for value in inks if value > mean_ink)
        filters = len(self.registry.filter_counts())
        return ("STATS total=%d active=%d removed=%d mean_w=%d median_w=%d "
                "p90_w=%d mean_rev=%d max_rev=%d inksum=%d outliers=%d filters=%d" % (
                    total, total_active, removed, mean_w, median_w, p90_w,
                    mean_rev, max_rev, inksum, outliers, filters))
