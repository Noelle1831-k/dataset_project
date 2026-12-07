"""Statistical rollups and canonical report rendering."""

from lexer import ensure_keys
from domain import (MARGIN_SCALE, format_pct, margin_bps, trunc_div,
                    valid_id)


class MetricsCalculator:
    """Computes integer statistics over a stable snapshot of entities."""

    def mean_bps(self, values):
        return trunc_div(sum(values), len(values)) if values else 0

    def median_bps(self, values):
        data = sorted(values)
        if not data:
            return 0
        middle = len(data) // 2
        if len(data) % 2 == 1:
            return data[middle]
        return trunc_div(data[middle - 1] + data[middle], 2)

    def percentile_bps(self, values, percentile):
        data = sorted(values)
        if not data:
            return 0
        index = ((len(data) - 1) * percentile) // 100
        return data[index]

    def rollup(self, entities):
        revenue = sum(item.revenue for item in entities)
        cost = sum(item.cost for item in entities)
        profit = revenue - cost
        margins = [item.bps for item in entities]
        best = sorted(entities, key=lambda item: (-item.bps, item.id))[0]
        worst = sorted(entities, key=lambda item: (item.bps, item.id))[0]
        return ("REPORT count=%d revenue=%d cost=%d profit=%d margin_bps=%d "
                "margin_pct=%s avg_margin_bps=%d median_margin_bps=%d "
                "p90_margin_bps=%d loss_count=%d best_id=%s worst_id=%s"
                % (len(entities), revenue, cost, profit,
                   margin_bps(revenue, cost), format_pct(margin_bps(revenue, cost)),
                   self.mean_bps(margins), self.median_bps(margins),
                   self.percentile_bps(margins, 90),
                   sum(1 for item in entities if item.profit < 0),
                   best.id, worst.id))

    def single(self, entity):
        return ("REPORT id=%s revenue=%d cost=%d profit=%d margin_bps=%d "
                "margin_pct=%s grade=%s alert=%s"
                % (entity.id, entity.revenue, entity.cost, entity.profit,
                   entity.bps, format_pct(entity.bps), entity.grade,
                   entity.alert))


def run_report(registry, calculator, params):
    error = ensure_keys(params, {"id"})
    if error:
        return [error]
    if registry.count() == 0:
        return ["ERR EMPTY"]
    entity_id = params.get("id")
    if entity_id is None:
        return [calculator.rollup(registry.entities())]
    if not valid_id(entity_id):
        return ["ERR ARG"]
    entity = registry.find(entity_id)
    if entity is None:
        return ["ERR NOT_FOUND"]
    return [calculator.single(entity)]
