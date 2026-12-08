from domain import severity


def format_node(node, revision=None):
    line = ("NODE id=%s ip=%s zone=%s kind=%s risk=%d state=%s alert=%s" %
            (node.id, node.ip, node.zone, node.kind, node.risk,
             node.state, severity(node.risk, node.state)))
    if revision is not None:
        line += " rev=%d" % revision
    return line


def median(values):
    if not values:
        return 0
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2


def percentile90(values):
    if not values:
        return 0
    index = (90 * len(values) + 99) // 100 - 1
    return values[index]


def build_report(nodes, revision):
    active = [node for node in nodes if node.state != "SUPPRESSED"]
    values = sorted(node.risk for node in active)
    critical = sum(1 for node in active if node.risk >= 900)
    high = sum(1 for node in active if 750 <= node.risk < 900)
    total = sum(values)
    mean = total // len(values) if values else 0
    low = values[0] if values else 0
    high_value = values[-1] if values else 0
    return ("REPORT nodes=%d active=%d suppressed=%d critical=%d high=%d "
            "mean=%d median=%d p90=%d min=%d max=%d rev=%d" %
            (len(nodes), len(active), len(nodes) - len(active), critical, high,
             mean, median(values), percentile90(values), low, high_value, revision))
