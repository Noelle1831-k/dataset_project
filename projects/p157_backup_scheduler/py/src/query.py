from parser import DESTINATIONS, FREQUENCIES, parse_enum, parse_int


def filter_jobs(store, args):
    if not args:
        return None, "ERR SYNTAX"
    mode = args[0].upper()
    if mode == "ALL":
        if len(args) != 1:
            return None, "ERR SYNTAX"
        return store.ordered(), None
    if mode in ("DEST", "FREQ", "NAME", "ENABLED"):
        if len(args) != 2:
            return None, "ERR SYNTAX"
    else:
        return None, "ERR SYNTAX"
    raw = args[1]
    if mode == "DEST":
        wanted, err = parse_enum(raw, DESTINATIONS)
        if err:
            return None, err
        selected = [job for job in store.ordered() if job.dest == wanted]
    elif mode == "FREQ":
        wanted, err = parse_enum(raw, FREQUENCIES)
        if err:
            return None, err
        selected = [job for job in store.ordered() if job.freq == wanted]
    elif mode == "ENABLED":
        wanted, err = parse_int(raw, 0, 1)
        if err:
            return None, err
        selected = [job for job in store.ordered() if job.enabled == wanted]
    else:
        selected = [job for job in store.ordered() if raw in job.name]
    return selected, None


def job_line(job):
    return "JOB %d %s %s %s %d %d %d %d" % (
        job.id, job.name, job.dest, job.freq, job.priority,
        job.size, job.enabled, job.last_day)


def render_jobs(jobs):
    lines = ["JOBS %d" % len(jobs)]
    for job in jobs:
        lines.append(job_line(job))
    return lines
