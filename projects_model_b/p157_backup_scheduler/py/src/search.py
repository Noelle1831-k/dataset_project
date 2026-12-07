"""Predicate filtering, multi-key sorting and top-K leaderboard selection."""

from domain import job_score


def match(job, bounds):
    """Evaluate every supplied predicate; absent keys are wildcards."""
    if "freq" in bounds and job["freq"] != bounds["freq"]:
        return False
    if "dest" in bounds and job["dest"] != bounds["dest"]:
        return False
    if "status" in bounds and job["status"] != bounds["status"]:
        return False
    if "min_size" in bounds and job["size"] < bounds["min_size"]:
        return False
    if "max_size" in bounds and job["size"] > bounds["max_size"]:
        return False
    return True


def filter_jobs(registry, bounds):
    """Ascending-id projection of jobs satisfying the bounds."""
    rows = [job for job in registry.jobs() if match(job, bounds)]
    return rows


def rank_key(job):
    """Score desc, then priority desc, then id ascending."""
    return (-job_score(job), -job["priority"], job["id"])


def leaderboard(registry, top):
    """Top-K jobs under the canonical multi-key ordering."""
    rows = sorted(registry.jobs(), key=rank_key)
    return rows[:top]


def sort_by_size(registry):
    """Size descending view used by capacity pressure checks."""
    return sorted(registry.jobs(), key=lambda job: (-job["size"], job["id"]))


def count_matching(registry, bounds):
    """Cheap cardinality probe without materialising the projection."""
    total = 0
    for job in registry.jobs():
        if match(job, bounds):
            total += 1
    return total
