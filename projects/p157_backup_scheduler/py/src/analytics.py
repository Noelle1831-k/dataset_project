def compute_stats(store):
    jobs = store.ordered()
    total_size = 0
    enabled = 0
    by_dest = {"LOCAL": 0, "EXTERNAL": 0, "CLOUD": 0}
    for job in jobs:
        total_size += job.size
        by_dest[job.dest] += job.size
        if job.enabled == 1:
            enabled += 1
    count = len(jobs)
    average = total_size // count if count > 0 else 0
    return {
        "count": count,
        "enabled": enabled,
        "total_size": total_size,
        "average": average,
        "local": by_dest["LOCAL"],
        "external": by_dest["EXTERNAL"],
        "cloud": by_dest["CLOUD"],
    }


def render_stats(stats):
    return "STATS %d %d %d %d %d %d %d" % (
        stats["count"], stats["enabled"], stats["total_size"],
        stats["average"], stats["local"], stats["external"], stats["cloud"])
