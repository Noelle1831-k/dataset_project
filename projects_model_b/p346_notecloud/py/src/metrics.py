"""Statistical rollups and canonical report formatting."""

from lexer import ProtocolError, decode_int, reject_unknown
from domain import format_tags, lower_median, WORDS_MAX, check_words

REPORT_KEYS = ("nb",)


def summarize(reg, rows):
    """Compute count, word total, floored mean, lower median and pin count."""
    count = len(rows)
    total = 0
    pinned = 0
    words = []
    for note in rows:
        total += note.words
        words.append(note.words)
        if note.pinned == 1:
            pinned += 1
    words.sort()
    mean = 0 if count == 0 else total // count
    median = lower_median(words)
    return {"count": count, "total": total, "mean": mean,
            "median": median, "pinned": pinned}


def tag_profile(rows):
    """Return the most frequent tag and the number of distinct tags."""
    counts = {}
    for note in rows:
        for tag in note.tags:
            counts[tag] = counts.get(tag, 0) + 1
    if not counts:
        return "-", 0
    best = None
    for tag in sorted(counts.keys()):
        if best is None or counts[tag] > counts[best]:
            best = tag
    return best, len(counts)


def build_report(reg, params):
    """Render the REPORT line for one notebook or the whole workspace."""
    reject_unknown(params, REPORT_KEYS)
    nb_id = None
    if "nb" in params:
        nb_id = decode_int(params["nb"])
        if reg.notebook(nb_id) is None:
            raise ProtocolError("NO_NB")
    rows = reg.notes_in(nb_id) if nb_id is not None else reg.live_notes()
    stats = summarize(reg, rows)
    top_tag, distinct = tag_profile(rows)
    label = "ALL" if nb_id is None else str(nb_id)
    return ["OK REPORT nb=%s notes=%d words=%d mean=%d median=%d pinned=%d "
            "top_tag=%s ntags=%d rev=%d"
            % (label, stats["count"], stats["total"], stats["mean"],
               stats["median"], stats["pinned"], top_tag, distinct,
               reg.rev)]


def scaled_score(stats, weight=100):
    """Deterministic density score used by diagnostics (words per note)."""
    if stats["count"] == 0:
        return 0
    value = stats["total"] * weight // stats["count"]
    return min(value, WORDS_MAX)
