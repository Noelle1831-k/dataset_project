from parser import parse_int


def rank_key(job):
    return (-job.priority, -job.size, job.id)


def plan_key(job):
    return (-job.priority, job.size, job.id)


def rank_jobs(store, raw_k):
    k, err = parse_int(raw_k, 1, 1000000)
    if err:
        return None, err
    jobs = sorted(store.ordered(), key=rank_key)
    return jobs[:k], None


def is_due(job, day):
    if job.last_day < 0:
        return True
    if day < job.last_day:
        return False
    age = day - job.last_day
    if job.freq == "DAILY":
        return age >= 1
    if job.freq == "WEEKLY":
        return age >= 7
    return age >= 30


def due_jobs(store, day):
    selected = []
    for job in store.ordered():
        if job.enabled == 1 and is_due(job, day):
            selected.append(job)
    return sorted(selected, key=plan_key)


def render_ranked(jobs):
    lines = ["RANK %d" % len(jobs)]
    position = 1
    for job in jobs:
        lines.append("RANKED %d %d %s %d %d" % (
            position, job.id, job.name, job.priority, job.size))
        position += 1
    return lines
