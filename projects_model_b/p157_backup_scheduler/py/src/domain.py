"""Backup job entities, schedule constants, statuses and invariant checks."""

FREQ_PERIOD = {"daily": 1, "weekly": 7, "monthly": 30}
FREQ_WEIGHT = {"daily": 30, "weekly": 20, "monthly": 10}
STATUSES = ("READY", "DEGRADED", "SUSPENDED")
MIN_SIZE = 0
MAX_SIZE = 1000000
MAX_PRIORITY = 100
MAX_BYTES = 1000000000
SUSTAIN_LIMIT = 3


class DomainError(Exception):
    """Invariant violation expressed as a protocol error code."""

    def __init__(self, code):
        super().__init__(code)
        self.code = code


def check_freq(text):
    """Return the canonical frequency or raise BAD_FREQ."""
    if text not in FREQ_PERIOD:
        raise DomainError("BAD_FREQ")
    return text


def check_priority(value):
    """Clamp-free priority validation over the inclusive 0..100 band."""
    if value < 0 or value > MAX_PRIORITY:
        raise DomainError("BAD_PRIORITY")
    return value


def check_size(value):
    """Backup payload size in whole megabytes, bounded for arithmetic safety."""
    if value < MIN_SIZE or value > MAX_SIZE:
        raise DomainError("BAD_SIZE")
    return value


def job_score(job):
    """Integer load score, always non-negative so floor division is portable."""
    return (job["size"] * FREQ_WEIGHT[job["freq"]]) // 10 + job["priority"] * 100


def new_job(job_id, src, dest, freq, size, priority):
    """Build a fresh job record with zeroed runtime counters."""
    return {
        "id": job_id,
        "src": src,
        "dest": dest,
        "freq": check_freq(freq),
        "size": check_size(size),
        "priority": check_priority(priority),
        "status": "READY",
        "runs": 0,
        "failures": 0,
        "bytes": 0,
        "last": "none",
    }


def clone_job(job):
    """Shallow copy is enough: every field is scalar."""
    return dict(job)


def settle_success(job):
    """Successful run clears the failure streak and restores READY."""
    job["failures"] = 0
    job["status"] = "READY"
    return job


def bump_failure(job):
    """Advance the failure streak, escalating at the sustain limit."""
    job["failures"] += 1
    if job["failures"] >= SUSTAIN_LIMIT:
        job["status"] = "SUSPENDED"
    else:
        job["status"] = "DEGRADED"
    return job


def period_days(freq):
    """Scheduling period expressed in days for reporting."""
    return FREQ_PERIOD[check_freq(freq)]
