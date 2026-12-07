"""Integer statistical rollups and canonical report rendering."""

from search import count_overlaps


class MetricsCalculator:
    """Computes deterministic area and geometry statistics."""

    def __init__(self, registry):
        self.registry = registry

    def item_report(self, element):
        perimeter = 2 * (element.w + element.h)
        return f"REPORT id={element.eid} area={element.area} perimeter={perimeter}"

    def summary_report(self):
        elements = self.registry.all()
        if not elements:
            return (
                "REPORT count=0 area_total=0 area_mean=0 area_median=0 "
                "area_p90=0 bbox_w=0 bbox_h=0 overlaps=0 occupancy_bp=0"
            )
        areas = sorted(item.area for item in elements)
        total = sum(areas)
        count = len(areas)
        median = areas[count // 2]
        if count % 2 == 0:
            median = (areas[count // 2 - 1] + areas[count // 2]) // 2
        rank = (9 * count + 9) // 10
        p90 = areas[rank - 1]
        bbox = self.registry.bounds()
        overlaps = count_overlaps(elements)
        occupancy = total * 10000 // 1000000
        return (
            f"REPORT count={count} area_total={total} area_mean={total // count} "
            f"area_median={median} area_p90={p90} bbox_w={bbox[2]} "
            f"bbox_h={bbox[3]} overlaps={overlaps} occupancy_bp={occupancy}"
        )


def render_filter(plan_result):
    """Render FILTER rows followed by the matching count."""
    lines = [item.row() for item in plan_result]
    lines.append(f"COUNT n={len(plan_result)}")
    return lines
