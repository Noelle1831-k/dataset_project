from domain import STATUSES, Job


class Registry:
    def __init__(self):
        self.jobs = {}

    def add(self, job):
        if job.id in self.jobs:
            return False
        self.jobs[job.id] = job
        return True

    def put(self, job):
        self.jobs[job.id] = job

    def get(self, job_id):
        return self.jobs.get(job_id)

    def has(self, job_id):
        return job_id in self.jobs

    def remove(self, job_id):
        if job_id not in self.jobs:
            return False
        del self.jobs[job_id]
        return True

    def values(self):
        return [self.jobs[key] for key in sorted(self.jobs.keys())]

    def count(self):
        return len(self.jobs)

    def status_counts(self):
        counts = {status: 0 for status in STATUSES}
        for job in self.jobs.values():
            counts[job.status] += 1
        return counts

    def snapshot(self, job_id):
        job = self.jobs.get(job_id)
        return None if job is None else job.snapshot()

    def restore(self, job_id, snapshot):
        if snapshot is None:
            self.jobs.pop(job_id, None)
        else:
            self.jobs[job_id] = Job.from_snapshot(snapshot)

    def totals(self):
        total = 0
        translated = 0
        for job in self.jobs.values():
            total += job.total
            translated += job.translated
        return total, translated
