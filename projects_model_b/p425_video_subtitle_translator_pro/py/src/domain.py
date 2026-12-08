from dataclasses import dataclass

PENDING = "PENDING"
ACTIVE = "ACTIVE"
BLOCKED = "BLOCKED"
REVIEW = "REVIEW"
READY = "READY"
FINALIZED = "FINALIZED"
STATUSES = (PENDING, ACTIVE, BLOCKED, REVIEW, READY, FINALIZED)
QUALITY_FLOOR = 2500
READY_QUALITY = 8000


@dataclass
class Job:
    id: str
    lang: str
    total: int
    chars: int
    translated: int = 0
    quality: int = 0
    attempts: int = 0
    status: str = PENDING
    final_score: int = -1

    def snapshot(self):
        return {
            "id": self.id,
            "lang": self.lang,
            "total": self.total,
            "chars": self.chars,
            "translated": self.translated,
            "quality": self.quality,
            "attempts": self.attempts,
            "status": self.status,
            "final_score": self.final_score,
        }

    @classmethod
    def from_snapshot(cls, snap):
        return cls(
            snap["id"], snap["lang"], snap["total"], snap["chars"],
            snap["translated"], snap["quality"], snap["attempts"],
            snap["status"], snap["final_score"],
        )

    def clone(self):
        return Job.from_snapshot(self.snapshot())


def make_job(job_id, lang, segments, chars):
    return Job(id=job_id, lang=lang, total=segments, chars=chars)


def derive_status(translated, quality, total):
    if quality < QUALITY_FLOOR:
        return BLOCKED
    if translated >= total and quality >= READY_QUALITY:
        return READY
    if translated >= total:
        return REVIEW
    if translated > 0:
        return ACTIVE
    return PENDING


def coverage_bps(job):
    if job.total <= 0:
        return 0
    return job.translated * 10000 // job.total


def projected_score(job):
    efficiency = 10000 - (job.attempts - 1) * 400
    if efficiency < 0:
        efficiency = 0
    return (job.quality * 6 + coverage_bps(job) * 3 + efficiency) // 10


def score_of(job):
    return job.final_score if job.final_score >= 0 else projected_score(job)


def progress_text(job):
    return f"{job.translated}/{job.total}"
