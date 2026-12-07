"""Integer statistical rollups and canonical output formatters."""

from domain import job_score


def summarize(jobs):
    """Mean/median/p95/outlier summary over non-negative integer sizes."""
    count = len(jobs)
    if count == 0:
        return {"n": 0, "total": 0, "mean": 0, "median": 0, "p95": 0, "outliers": 0}
    values = sorted(job["size"] for job in jobs)
    total = sum(values)
    mean = total // count
    mid = count // 2
    if count % 2 == 1:
        median = values[mid]
    else:
        median = (values[mid - 1] + values[mid]) // 2
    index = ((count - 1) * 95) // 100
    p95 = values[index]
    outliers = 0
    for value in values:
        if value > median * 2:
            outliers += 1
    return {
        "n": count,
        "total": total,
        "mean": mean,
        "median": median,
        "p95": p95,
        "outliers": outliers,
    }


def render_job(job):
    """One-line filter projection."""
    return "JOB id=%s freq=%s dest=%s size=%d status=%s priority=%d" % (
        job["id"], job["freq"], job["dest"], job["size"], job["status"], job["priority"])


def render_rank(position, job):
    """Leaderboard row with the derived load score."""
    return "RANK n=%d id=%s score=%d" % (position, job["id"], job_score(job))


def render_inspect(job):
    """Full detail line, including counters and the derived score."""
    return (
        "INSPECT id=%s src=%s dest=%s freq=%s size=%d priority=%d status=%s "
        "runs=%d failures=%d bytes=%d score=%d"
        % (job["id"], job["src"], job["dest"], job["freq"], job["size"],
           job["priority"], job["status"], job["runs"], job["failures"],
           job["bytes"], job_score(job)))


def render_report(registry, journal):
    """Five-line aggregate report."""
    stats = summarize(registry.jobs())
    buckets = registry.count_status()
    return [
        "REPORT jobs=%d" % stats["n"],
        "STATUS READY=%d DEGRADED=%d SUSPENDED=%d"
        % (buckets["READY"], buckets["DEGRADED"], buckets["SUSPENDED"]),
        "BYTES total=%d" % stats["total"],
        "SIZE mean=%d median=%d p95=%d outliers=%d"
        % (stats["mean"], stats["median"], stats["p95"], stats["outliers"]),
        "JOURNAL depth=%d last=%s" % (journal.depth(), journal.last_op()),
    ]
