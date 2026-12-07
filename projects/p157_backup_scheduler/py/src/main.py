import sys
from analytics import compute_stats, render_stats
from history import History
from mutations import add_job, delete_job, plan_jobs, toggle_job, update_job
from parser import parse_int, parse_line, require_args
from query import filter_jobs, render_jobs
from ranking import rank_jobs, render_ranked
from store import Store


class Engine:
    def __init__(self):
        self.store = Store()
        self.history = History()

    def attempt(self, function, args, success):
        self.history.record(self.store)
        err = function(self.store, args)
        if err:
            self.store = self.history.undo()
            return [err]
        return [success]

    def query(self, args):
        if not args:
            return ["ERR SYNTAX"]
        mode = args[0].upper()
        if mode == "RANK":
            if len(args) != 2:
                return ["ERR SYNTAX"]
            jobs, err = rank_jobs(self.store, args[1])
            return [err] if err else render_ranked(jobs)
        if mode == "STATS":
            if len(args) != 1:
                return ["ERR SYNTAX"]
            return [render_stats(compute_stats(self.store))]
        jobs, err = filter_jobs(self.store, args)
        return [err] if err else render_jobs(jobs)

    def plan(self, args):
        if len(args) != 2:
            return ["ERR SYNTAX"]
        day, err = parse_int(args[0], 0, 100000)
        if err:
            return [err]
        capacity, err = parse_int(args[1], 0, 10000000)
        if err:
            return [err]
        self.history.record(self.store)
        runs, used = plan_jobs(self.store, day, capacity)
        lines = ["PLAN %d %d %d" % (len(runs), used, capacity - used)]
        for job in runs:
            lines.append("RUN %d %s %d" % (job.id, job.name, job.size))
        return lines

    def execute(self, line):
        parsed = parse_line(line)
        if parsed is None:
            return None, False
        cmd, args = parsed
        if cmd == "QUIT":
            return [], True
        if cmd == "ADD":
            if require_args(args, 6):
                return ["ERR SYNTAX"], False
            job_id, err = parse_int(args[0], 1, 1000000)
            if err:
                return [err], False
            return self.attempt(add_job, args, "ADDED %d" % job_id), False
        if cmd == "UPDATE":
            if require_args(args, 3):
                return ["ERR SYNTAX"], False
            job_id, err = parse_int(args[0], 1, 1000000)
            if err:
                return [err], False
            return self.attempt(update_job, args,
                                "UPDATED %d" % job_id), False
        if cmd == "DELETE":
            if require_args(args, 1):
                return ["ERR SYNTAX"], False
            job_id, err = parse_int(args[0], 1, 1000000)
            if err:
                return [err], False
            return self.attempt(delete_job, args,
                                "DELETED %d" % job_id), False
        if cmd == "TOGGLE":
            if require_args(args, 1):
                return ["ERR SYNTAX"], False
            job_id, err = parse_int(args[0], 1, 1000000)
            if err:
                return [err], False
            lines = self.attempt(toggle_job, args, "TOGGLED %d" % job_id)
            if lines == ["TOGGLED %d" % job_id]:
                job = self.store.find(job_id)
                lines[0] += " %d" % job.enabled
            return lines, False
        if cmd == "UNDO":
            if args:
                return ["ERR SYNTAX"], False
            restored = self.history.undo()
            if restored is None:
                return ["ERR NO_HISTORY"], False
            self.store = restored
            return ["UNDO OK"], False
        if cmd == "QUERY":
            return self.query(args), False
        if cmd == "PLAN":
            return self.plan(args), False
        return ["ERR SYNTAX"], False


def main():
    engine = Engine()
    for raw in sys.stdin:
        lines, stop = engine.execute(raw)
        if lines:
            for line in lines:
                print(line)
        if stop:
            break


if __name__ == "__main__":
    main()
