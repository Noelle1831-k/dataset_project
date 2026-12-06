"""Job container, indexing helpers and snapshot support."""

from parser import DEFAULT_PRIORITY


def make_job(jid, src, dst, nbytes, pages):
    job = {
        "id": jid,
        "src": src,
        "dst": dst,
        "bytes": nbytes,
        "pages": pages,
        "priority": DEFAULT_PRIORITY,
        "status": "PENDING",
        "cost": 0,
        "quality": 0,
    }
    return job


class Store:
    """Flat dictionary index keyed by job id."""

    def __init__(self):
        self.jobs = {}

    def size(self):
        return len(self.jobs)

    def has(self, jid):
        return jid in self.jobs

    def get(self, jid):
        return self.jobs.get(jid)

    def require(self, jid):
        job = self.jobs.get(jid)
        if job is None:
            from parser import Err
            raise Err("MISSING")
        return job

    def put(self, job):
        self.jobs[job["id"]] = job
        return job

    def drop(self, jid):
        return self.jobs.pop(jid, None)

    def ids(self):
        return sorted(self.jobs.keys())

    def snapshot(self, jid):
        job = self.jobs.get(jid)
        if job is None:
            return None
        return dict(job)

    def restore(self, jid, snap):
        if snap is None:
            self.jobs.pop(jid, None)
        else:
            self.jobs[jid] = dict(snap)
        return snap

    def pending(self):
        return [job for job in self.jobs.values() if job["status"] == "PENDING"]

    def done(self):
        return [job for job in self.jobs.values() if job["status"] == "DONE"]

    def total_bytes(self):
        total = 0
        for job in self.jobs.values():
            total += job["bytes"]
        return total
