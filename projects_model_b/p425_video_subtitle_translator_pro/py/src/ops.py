import domain
from lexer import parse_id, parse_lang, parse_uint, reject_extra, require_keys


def fail(code):
    return False, [f"ERR {code}"]


def ok(lines):
    return True, lines


class OperationEngine:
    def __init__(self, registry, journal):
        self.registry = registry
        self.journal = journal

    def register(self, args):
        code = reject_extra(args, {"id", "lang", "segments", "chars"})
        if code:
            return fail("ARG")
        code = require_keys(args, ("id", "lang", "segments", "chars"))
        if code:
            return fail("ARG")
        job_id = parse_id(args["id"])
        lang = parse_lang(args["lang"])
        segments = parse_uint(args["segments"], 100000)
        chars = parse_uint(args["chars"], 10000000)
        if None in (job_id, lang, segments, chars) or segments < 1:
            return fail("ARG")
        if self.registry.has(job_id):
            return fail("EXISTS")
        job = domain.make_job(job_id, lang, segments, chars)
        self.registry.add(job)
        self.journal.record(job_id, None, "REGISTER")
        return ok([f"OK REGISTER id={job_id} lang={lang} status=PENDING total={segments}"])

    def update(self, args):
        code = reject_extra(args, {"id", "progress", "quality"})
        if code:
            return fail("ARG")
        code = require_keys(args, ("id",))
        if code:
            return fail("ARG")
        job_id = parse_id(args["id"])
        if job_id is None:
            return fail("ARG")
        if "progress" not in args and "quality" not in args:
            return fail("ARG")
        job = self.registry.get(job_id)
        if job is None:
            return fail("NOTFOUND")
        if job.status == domain.FINALIZED:
            return fail("STATE")
        progress = job.translated
        quality = job.quality
        if "progress" in args:
            progress = parse_uint(args["progress"], job.total)
            if progress is None or progress > job.total:
                return fail("ARG")
        if "quality" in args:
            quality = parse_uint(args["quality"], 10000)
            if quality is None:
                return fail("ARG")
        self.journal.record(job_id, job.snapshot(), "UPDATE")
        job.translated = progress
        job.quality = quality
        job.attempts += 1
        job.status = domain.derive_status(progress, quality, job.total)
        line = (f"OK UPDATE id={job.id} status={job.status} progress={progress} "
                f"quality={quality} attempts={job.attempts}")
        return ok([line])

    def finalize(self, args):
        code = reject_extra(args, {"id"})
        if code or require_keys(args, ("id",)):
            return fail("ARG")
        job_id = parse_id(args["id"])
        if job_id is None:
            return fail("ARG")
        job = self.registry.get(job_id)
        if job is None:
            return fail("NOTFOUND")
        if job.status != domain.READY:
            return fail("STATE")
        self.journal.record(job_id, job.snapshot(), "FINALIZE")
        job.final_score = domain.projected_score(job)
        job.status = domain.FINALIZED
        return ok([f"OK FINALIZE id={job.id} status=FINALIZED score={job.final_score}"])

    def remove(self, args):
        code = reject_extra(args, {"id"})
        if code or require_keys(args, ("id",)):
            return fail("ARG")
        job_id = parse_id(args["id"])
        if job_id is None:
            return fail("ARG")
        job = self.registry.get(job_id)
        if job is None:
            return fail("NOTFOUND")
        self.journal.record(job_id, job.snapshot(), "REMOVE")
        self.registry.remove(job_id)
        return ok([f"OK REMOVE id={job_id} status=REMOVED"])

    def rollback(self, args):
        code = reject_extra(args, {"id", "steps"})
        if code:
            return fail("ARG")
        code = require_keys(args, ("id", "steps"))
        if code:
            return fail("ARG")
        job_id = parse_id(args["id"])
        steps = parse_uint(args["steps"], 10)
        if job_id is None or steps is None or steps < 1:
            return fail("ARG")
        found, before = self.journal.take(job_id, steps)
        if not found:
            return fail("HISTORY")
        self.registry.restore(job_id, before)
        job = self.registry.get(job_id)
        status = "REMOVED" if job is None else job.status
        return ok([f"OK ROLLBACK id={job_id} steps={steps} status={status}"])
