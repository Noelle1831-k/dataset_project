"""Integer statistical rollups and canonical output formatting."""
def _median(values):
    if not values:
        return 0
    middle = len(values) // 2
    if len(values) % 2 == 1:
        return values[middle]
    return (values[middle - 1] + values[middle]) // 2

def report(registry):
    """Compute count, floor mean, floor median, and distinct cultures."""
    items = registry.all_items()
    count = len(items)
    if count == 0:
        return "REPORT count=0 avg=0 median=0 cultures=0"
    total = 0
    for item in items:
        total += item.score
    scores = sorted(item.score for item in items)
    return "REPORT count={} avg={} median={} cultures={}".format(
        count, total // count, _median(scores), registry.culture_count())

def inspect(registry, args):
    """Render one entity or a missing-id error."""
    if len(args) != 1:
        return "ERR BAD_ARG"
    item = registry.get(args[0])
    if item is None:
        return "ERR NOT_FOUND"
    return item.line()
