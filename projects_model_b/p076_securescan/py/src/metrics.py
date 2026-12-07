"""Statistical rollups, percentile ranks and canonical output lines."""
from domain import CATEGORY_WEIGHTS, auto_quarantine, severity, threat_index
from lexer import valid_id


def _median(sorted_risks):
    """Integer median: middle value, or exact floor of the even pair."""
    n = len(sorted_risks)
    if n == 0:
        return 0
    mid = n // 2
    if n % 2 == 1:
        return sorted_risks[mid]
    return (sorted_risks[mid - 1] + sorted_risks[mid]) // 2


def _p90(sorted_risks):
    """Nearest-rank 90th percentile using integer arithmetic only."""
    n = len(sorted_risks)
    if n == 0:
        return 0
    idx = (n * 90 + 99) // 100 - 1
    if idx < 0:
        idx = 0
    if idx > n - 1:
        idx = n - 1
    return sorted_risks[idx]


def _top_category(entities):
    if not entities:
        return "NONE"
    counts = {}
    for entity in entities:
        counts[entity.category] = counts.get(entity.category, 0) + 1
    best_name = "NONE"
    best_count = -1
    for name in sorted(CATEGORY_WEIGHTS):
        if name in counts and counts[name] > best_count:
            best_name = name
            best_count = counts[name]
    return best_name


def _stats(registry):
    entities = registry.all_entities()
    n = len(entities)
    if n == 0:
        return ["STATS count=0 open=0 quarantined=0 critical=0 "
                "mean=0 median=0 p90=0 top=NONE"]
    risks = sorted(e.risk for e in entities)
    total, open_count, quarantined, critical = registry.snapshot_counts()
    mean = sum(risks) // n
    line = ("STATS count=%d open=%d quarantined=%d critical=%d "
            "mean=%d median=%d p90=%d top=%s") % (
                total, open_count, quarantined, critical, mean,
                _median(risks), _p90(risks), _top_category(entities))
    return [line]


def _detail(registry, scan_id):
    entity = registry.get(scan_id)
    threats = [threat_index(e.risk, e.category)
               for e in registry.all_entities()]
    mine = threat_index(entity.risk, entity.category)
    fewer = 0
    for value in threats:
        if value < mine:
            fewer += 1
    pct = (1000 * fewer) // len(threats)
    return ["REPORT %s target=%s risk=%d threat=%d severity=%s "
            "status=%s size=%d pct=%d autoq=%d" % (
                entity.scan_id, entity.target, entity.risk, mine,
                severity(entity.risk), entity.status, entity.size_kb,
                pct, 1 if auto_quarantine(entity) else 0)]


def handle_report(registry, tokens):
    if len(tokens) > 2:
        return "SYNTAX", []
    if len(tokens) == 1:
        return None, _stats(registry)
    scan_id = tokens[1]
    if not valid_id(scan_id):
        return "BAD_ID", []
    if not registry.exists(scan_id):
        return "NO_ID", []
    return None, _detail(registry, scan_id)
