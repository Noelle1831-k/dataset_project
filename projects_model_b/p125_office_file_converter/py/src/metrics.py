"""Integer statistical rollups and canonical output formatting."""


def median(values):
    if not values:
        return 0
    ordered = sorted(values)
    middle = len(ordered) // 2
    if len(ordered) % 2:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile(values, percent):
    if not values:
        return 0
    ordered = sorted(values)
    rank = (percent * len(ordered) + 99) // 100
    if rank < 1:
        rank = 1
    return ordered[rank - 1]


def render_record(record):
    return ("REC id={} kind={} src={} dst={} size={} priority={} status={} score={} "
            "attempts={}".format(record["id"], record["kind"], record["src"], record["dst"],
                                 record["size"], record["priority"], record["status"],
                                 record["score"], record["attempts"]))


def render_metrics(registry, journal_depth):
    records = registry.all_records()
    sizes = [record["size"] for record in records]
    scores = [record["score"] for record in records]
    counts = registry.status_counts()
    kinds = registry.kind_counts()
    med = median(sizes)
    outliers = 0
    if med > 0:
        outliers = sum(1 for size in sizes if size > 2 * med)
    top_kind = "none"
    top_count = 0
    for kind in sorted(kinds):
        if kinds[kind] > top_count:
            top_kind = kind
            top_count = kinds[kind]
    total = sum(sizes)
    mean = total // len(sizes) if sizes else 0
    avg_score = sum(scores) // len(scores) if scores else 0
    return ("METRICS total={} queued={} converted={} failed={} total_kb={} mean_kb={} "
            "median_kb={} p90_kb={} max_kb={} avg_score={} outlier_kb={} top_kind={} "
            "journal={}").format(len(records), counts["queued"], counts["converted"],
                                  counts["failed"], total, mean, med, percentile(sizes, 90),
                                  max(sizes) if sizes else 0, avg_score, outliers, top_kind,
                                  journal_depth)
