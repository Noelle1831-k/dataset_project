import domain


def format_job(job):
    return (f"JOB id={job.id} lang={job.lang} status={job.status} "
            f"progress={domain.progress_text(job)} quality={job.quality} "
            f"score={domain.score_of(job)}")


def mean_int(values):
    if not values:
        return 0
    total = 0
    for value in values:
        total += value
    return total // len(values)


def median_int(values):
    ordered = sorted(values)
    if not ordered:
        return 0
    middle = len(ordered) // 2
    if len(ordered) % 2 == 1:
        return ordered[middle]
    return (ordered[middle - 1] + ordered[middle]) // 2


def percentile_int(values, percent):
    ordered = sorted(values)
    if not ordered:
        return 0
    index = (len(ordered) - 1) * percent // 100
    return ordered[index]


class MetricsCalculator:
    def __init__(self, registry):
        self.registry = registry

    def summarize(self):
        jobs = self.registry.values()
        qualities = [job.quality for job in jobs]
        scores = [domain.score_of(job) for job in jobs]
        total, translated = self.registry.totals()
        coverage = 0 if total == 0 else translated * 10000 // total
        median = median_int(qualities)
        outliers = sum(1 for value in qualities if value > median + 2500)
        reports = self.registry.status_counts()
        line = (f"REPORT jobs={len(jobs)} active={reports[domain.ACTIVE]} "
                f"finalized={reports[domain.FINALIZED]} coverage_bps={coverage} "
                f"avg_quality={mean_int(qualities)} median_quality={median} "
                f"p90_quality={percentile_int(qualities, 90)} "
                f"mean_score={mean_int(scores)} outliers={outliers}")
        top = sorted(jobs, key=lambda job: (-domain.score_of(job), job.id))
        if top:
            top_line = f"TOP id={top[0].id} score={domain.score_of(top[0])}"
        else:
            top_line = "TOP id=NONE score=0"
        return [line, top_line]
