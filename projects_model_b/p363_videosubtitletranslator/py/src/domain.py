"""Project entities, status vocabulary and invariant helpers."""
from dataclasses import dataclass

OPEN = "open"
PARTIAL = "partial"
COMPLETE = "complete"
LOCKED = "locked"
STATUSES = (OPEN, PARTIAL, COMPLETE, LOCKED)
FORMATS = ("srt", "vtt")
LANGS = ("en", "es", "fr", "de", "ja", "ko", "zh", "pt", "ru", "it")
MAX_CUES = 400000
MAX_CHARS = 8000000
LOW_COVERAGE = 5000


def unit_cost(cues, chars):
    """Deterministic integer credit cost for a cue/character footprint."""
    return cues * 7 + (chars + 3) // 4


def coverage_bps(segs, cues):
    """Coverage in basis points, floored, never negative."""
    if cues <= 0:
        return 0
    return (segs * 10000) // cues


def classify(segs, cues):
    """Map translated segments onto a lifecycle status."""
    if segs >= cues and cues > 0:
        return COMPLETE
    if segs <= 0:
        return OPEN
    return PARTIAL


def check_footprint(cues, chars):
    """Validate the aggregate size limits of one project."""
    if cues > MAX_CUES or chars > MAX_CHARS:
        return False
    return True


@dataclass
class Project:
    pid: str
    video: str
    src: str
    dst: str
    fmt: str
    cues: int
    chars: int
    cost: int
    rev: int
    status: str
    coverage: int
    segs: int


def build_project(pid, video, src, dst, fmt, cues, chars):
    """Construct a fresh open project with derived cost."""
    return Project(pid, video, src, dst, fmt, cues, chars,
                   unit_cost(cues, chars), 0, OPEN, 0, 0)


def snapshot(project):
    """Capture a flat copy suitable for journal replay."""
    return {
        "cues": project.cues, "chars": project.chars, "cost": project.cost,
        "rev": project.rev, "status": project.status,
        "coverage": project.coverage, "segs": project.segs,
    }


def restore(project, snap):
    """Write a previously captured snapshot back onto the entity."""
    project.cues = snap["cues"]
    project.chars = snap["chars"]
    project.cost = snap["cost"]
    project.rev = snap["rev"]
    project.status = snap["status"]
    project.coverage = snap["coverage"]
    project.segs = snap["segs"]
    return project


def refresh_cost(project):
    """Recompute derived cost after a footprint change."""
    project.cost = unit_cost(project.cues, project.chars)
    return project.cost
