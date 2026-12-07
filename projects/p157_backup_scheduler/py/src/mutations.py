from parser import (DESTINATIONS, FREQUENCIES, UPDATE_FIELDS, parse_enum,
                    parse_int, parse_name)
from store import Job
from ranking import due_jobs


def add_job(store, args):
    if len(args) != 6:
        return "ERR SYNTAX"
    job_id, err = parse_int(args[0], 1, 1000000)
    if err:
        return err
    name, err = parse_name(args[1])
    if err:
        return err
    dest, err = parse_enum(args[2], DESTINATIONS)
    if err:
        return err
    freq, err = parse_enum(args[3], FREQUENCIES)
    if err:
        return err
    priority, err = parse_int(args[4], 1, 5)
    if err:
        return err
    size, err = parse_int(args[5], 0, 1000000)
    if err:
        return err
    if store.find(job_id) is not None:
        return "ERR DUPLICATE"
    store.jobs[job_id] = Job(job_id, name, dest, freq, priority, size)
    return None


def update_job(store, args):
    if len(args) != 3:
        return "ERR SYNTAX"
    job_id, err = parse_int(args[0], 1, 1000000)
    if err:
        return err
    job = store.find(job_id)
    if job is None:
        return "ERR NOT_FOUND"
    field = args[1].upper()
    if field not in UPDATE_FIELDS:
        return "ERR RANGE"
    value = args[2]
    if field == "NAME":
        parsed, err = parse_name(value)
    elif field == "DEST":
        parsed, err = parse_enum(value, DESTINATIONS)
    elif field == "FREQ":
        parsed, err = parse_enum(value, FREQUENCIES)
    elif field == "PRIORITY":
        parsed, err = parse_int(value, 1, 5)
    else:
        parsed, err = parse_int(value, 0, 1000000)
    if err:
        return err
    if field == "NAME":
        job.name = parsed
    elif field == "DEST":
        job.dest = parsed
    elif field == "FREQ":
        job.freq = parsed
    elif field == "PRIORITY":
        job.priority = parsed
    else:
        job.size = parsed
    return None


def delete_job(store, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    job_id, err = parse_int(args[0], 1, 1000000)
    if err:
        return err
    if not store.remove(job_id):
        return "ERR NOT_FOUND"
    return None


def toggle_job(store, args):
    if len(args) != 1:
        return "ERR SYNTAX"
    job_id, err = parse_int(args[0], 1, 1000000)
    if err:
        return err
    job = store.find(job_id)
    if job is None:
        return "ERR NOT_FOUND"
    job.enabled = 0 if job.enabled == 1 else 1
    return None


def plan_jobs(store, day, capacity):
    selected = due_jobs(store, day)
    runs = []
    used = 0
    for job in selected:
        if job.size > capacity - used:
            continue
        job.last_day = day
        used += job.size
        runs.append(job)
    return runs, used
