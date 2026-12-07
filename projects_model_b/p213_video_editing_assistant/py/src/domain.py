"""Clip entity invariants and deterministic edit scoring."""

ACTIONS = ("TRIM", "COLOR_BOOST", "STABILIZE", "REFRAME", "KEEP", "BALANCE")
SORTS = ("score", "id", "duration")
METRICS = ("score", "quality", "duration")
MAX_JOURNAL = 64


def score_for(quality, motion, tilt):
    """Compute deterministic edit-quality score in basis points."""
    return quality * 60 + (100 - abs(motion - 45)) * 25 + (100 - abs(tilt - 50)) * 15


def action_for(duration, quality, motion, tilt, score):
    """Choose the highest-priority suggested edit."""
    if duration > 180000:
        return "TRIM"
    if quality < 45:
        return "COLOR_BOOST"
    if motion >= 78:
        return "STABILIZE"
    if tilt >= 68:
        return "REFRAME"
    if score >= 7200:
        return "KEEP"
    return "BALANCE"


def make_clip(cid, duration, quality, motion, tilt):
    """Build a validated clip dictionary."""
    if not 1000 <= duration <= 600000 or not 0 <= quality <= 100:
        raise ValueError("RANGE")
    if not 0 <= motion <= 100 or not 0 <= tilt <= 100:
        raise ValueError("RANGE")
    score = score_for(quality, motion, tilt)
    return {"id": cid, "dur": duration, "quality": quality, "motion": motion,
            "tilt": tilt, "score": score,
            "action": action_for(duration, quality, motion, tilt, score)}


def update_clip(clip, quality=None, motion=None, tilt=None):
    """Return a recalculated copy of an existing clip."""
    quality = clip["quality"] if quality is None else quality
    motion = clip["motion"] if motion is None else motion
    tilt = clip["tilt"] if tilt is None else tilt
    if not 0 <= quality <= 100 or not 0 <= motion <= 100 or not 0 <= tilt <= 100:
        raise ValueError("RANGE")
    score = score_for(quality, motion, tilt)
    result = dict(clip)
    result.update({"quality": quality, "motion": motion, "tilt": tilt, "score": score,
                   "action": action_for(clip["dur"], quality, motion, tilt, score)})
    return result
