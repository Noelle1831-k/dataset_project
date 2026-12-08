"""Integer statistical rollups and canonical protocol line formatters."""

from domain import STATUS_LABELS


def rank_index(count, numerator, denominator):
    """Zero-based index of the ceil(numerator*count/denominator)-th value."""
    if count <= 0:
        return 0
    index = (numerator * count + denominator - 1) // denominator - 1
    return 0 if index < 0 else index


class MetricsCalculator:
    """Derives count/sum/mean/median/p90/outliers from live ledger entries."""

    def __init__(self, registry):
        self.registry = registry

    def snapshot(self):
        """Return the full integer rollup packet."""
        values = sorted(item.amount for item in self.registry.active_items())
        count = len(values)
        if count == 0:
            return {"count": 0, "sum": 0, "mean": 0, "median": 0,
                    "p90": 0, "max": 0, "min": 0, "outliers": 0}
        total = sum(values)
        mean = total // count
        middle = count // 2
        if count % 2 == 1:
            median = values[middle]
        else:
            median = (values[middle - 1] + values[middle]) // 2
        p90 = values[rank_index(count, 9, 10)]
        outliers = 0
        for value in values:
            if value > 2 * median:
                outliers += 1
        return {"count": count, "sum": total, "mean": mean, "median": median,
                "p90": p90, "max": values[-1], "min": values[0],
                "outliers": outliers}


def fmt_err(code):
    """Render a protocol error line."""
    return "ERR %s" % code


def fmt_init(payload):
    """Render the INIT acknowledgement."""
    return "OK cash=%d revenue=%d opex=%d turn=%d" % (
        payload["cash"], payload["revenue"], payload["opex"], payload["turn"])


def fmt_act(payload):
    """Render the ACT acknowledgement."""
    return "OK action=%d turn=%d cash=%d score=%d" % (
        payload["id"], payload["turn"], payload["cash"], payload["score"])


def fmt_step(payload):
    """Render the STEP settlement line."""
    return "OK turn=%d cash=%d revenue=%d opex=%d profit=%d" % (
        payload["turn"], payload["cash"], payload["revenue"],
        payload["opex"], payload["profit"])


def fmt_undo(payload):
    """Render the UNDO rollback acknowledgement."""
    return "OK reverted=%d turn=%d cash=%d actions=%d" % (
        payload["reverted"], payload["turn"], payload["cash"],
        payload["actions"])


def fmt_report(payload):
    """Render REPORT plus STATE plus the alert footer."""
    state = payload["state"]
    alerts = payload["alerts"]
    flags = ",".join(alerts) if alerts else "NONE"
    first = "REPORT score=%d profit=%d margin_bp=%d verdict=%s" % (
        payload["score"], payload["profit"], payload["margin_bp"],
        payload["verdict"])
    second = ("STATE cash=%d revenue=%d opex=%d price_bp=%d staff=%d "
              "market_bp=%d turn=%d actions=%d status=%s") % (
                  state["cash"], state["revenue"], state["opex"], state["price_bp"],
                  state["staff"], state["market_bp"], state["turn"],
                  state["actions"], state["status"])
    third = "ALERT count=%d flags=%s" % (len(alerts), flags)
    return [first, second, third]


def fmt_stats(packet):
    """Render the STATS rollup line."""
    return ("STATS count=%d sum=%d mean=%d median=%d p90=%d max=%d min=%d "
            "outliers=%d") % (packet["count"], packet["sum"], packet["mean"],
                              packet["median"], packet["p90"], packet["max"],
                              packet["min"], packet["outliers"])


def fmt_query(rows, count):
    """Render query rows followed by the END footer."""
    lines = []
    for item in rows:
        lines.append("ROW id=%d kind=%s amount=%d turn=%d status=%s" % (
            item.id, item.kind, item.amount, item.turn,
            STATUS_LABELS[item.status]))
    lines.append("END count=%d" % count)
    return lines
