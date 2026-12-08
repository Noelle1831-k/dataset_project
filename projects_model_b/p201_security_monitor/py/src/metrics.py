"""Statistical rollups, percentile helpers and canonical formatters."""

import domain
from registry import proto_counts


def median_bytes(sorted_values):
    """Lower-median-of-two integer median; 0 for an empty series."""
    total = len(sorted_values)
    if total == 0:
        return 0
    middle = total // 2
    if total % 2 == 1:
        return sorted_values[middle]
    return (sorted_values[middle - 1] + sorted_values[middle]) // 2


def percentile(sorted_values, rank_percent):
    """Nearest-rank percentile with integer arithmetic."""
    total = len(sorted_values)
    if total == 0:
        return 0
    rank = (rank_percent * total + 99) // 100
    index = min(total - 1, max(0, rank - 1))
    return sorted_values[index]


def compute_stats(flows):
    """Aggregate volume, severity and protocol rollups."""
    values = sorted(flow.nbytes for flow in flows)
    total_bytes = sum(values)
    count = len(flows)
    mean = total_bytes // count if count else 0
    severity = {label: 0 for label in domain.SEVERITY_ORDER}
    for flow in flows:
        severity[flow.severity] += 1
    return {"flows": count, "alerts": sum(flow.alert for flow in flows),
            "bytes_total": total_bytes, "bytes_mean": mean,
            "bytes_median": median_bytes(values),
            "bytes_p95": percentile(values, 95),
            "severity": severity, "protos": proto_counts(flows)}


def render_flow(flow):
    """Canonical one-line FILTER row."""
    return ("FLOW id=%s src=%s dst=%s proto=%s bytes=%d port=%d score=%d severity=%s"
            % (flow.flow_id, flow.src, flow.dst, flow.proto, flow.nbytes,
               flow.port, flow.score, flow.severity))


def render_rank(position, flow):
    """Canonical one-line LEADERBOARD row."""
    return ("RANK pos=%d id=%s score=%d severity=%s"
            % (position, flow.flow_id, flow.score, flow.severity))


def render_report(stats):
    """Single-line REPORT payload with fixed section order."""
    severity = stats["severity"]
    protos = stats["protos"]
    return ("REPORT flows=%d alerts=%d bytes_total=%d bytes_mean=%d bytes_median=%d "
            "bytes_p95=%d severity=CRITICAL:%d,HIGH:%d,MEDIUM:%d,LOW:%d "
            "protos=icmp:%d,tcp:%d,udp:%d"
            % (stats["flows"], stats["alerts"], stats["bytes_total"], stats["bytes_mean"],
               stats["bytes_median"], stats["bytes_p95"], severity["CRITICAL"],
               severity["HIGH"], severity["MEDIUM"], severity["LOW"],
               protos["icmp"], protos["tcp"], protos["udp"]))
