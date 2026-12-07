class Job:
    def __init__(self, job_id, name, dest, freq, priority, size):
        self.id = job_id
        self.name = name
        self.dest = dest
        self.freq = freq
        self.priority = priority
        self.size = size
        self.enabled = 1
        self.last_day = -1

    def copy(self):
        other = Job(self.id, self.name, self.dest, self.freq,
                    self.priority, self.size)
        other.enabled = self.enabled
        other.last_day = self.last_day
        return other


class Store:
    def __init__(self):
        self.jobs = {}

    def clone(self):
        result = Store()
        for job_id in self.jobs:
            result.jobs[job_id] = self.jobs[job_id].copy()
        return result

    def find(self, job_id):
        return self.jobs.get(job_id)

    def ordered(self):
        return [self.jobs[job_id] for job_id in sorted(self.jobs)]

    def count(self):
        return len(self.jobs)

    def remove(self, job_id):
        if job_id in self.jobs:
            del self.jobs[job_id]
            return True
        return False
