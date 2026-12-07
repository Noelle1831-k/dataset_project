"""Predicate filtering, range scans and deterministic multi-key ranking."""
import domain
import lexer

FILTER_KEYS = ("pri_min", "due_max", "tag")


def decode_filter(values):
    """Decode optional filter predicates, returning (predicates, detail)."""
    preds = {}
    for key in values:
        raw = values[key]
        if key == "pri_min":
            decoded = lexer.parse_int(raw, domain.PRI_MIN, domain.PRI_MAX, key)
        elif key == "due_max":
            decoded = lexer.parse_int(raw, domain.DUE_MIN, domain.DUE_MAX, key)
        else:
            decoded = lexer.parse_word(raw, key, domain.TAG_MAX)
        if not decoded.ok():
            return None, decoded.error
        preds[key] = decoded.value
    return preds, ""


def matches(task, preds):
    """AND-combine the active predicates against one task."""
    if "pri_min" in preds and task.pri < preds["pri_min"]:
        return False
    if "due_max" in preds and task.due > preds["due_max"]:
        return False
    if "tag" in preds and task.tag != preds["tag"]:
        return False
    return True


def filter_tasks(tasks, preds):
    """Apply predicates then order by score desc, due asc, dur asc, id asc."""
    hits = [task for task in tasks if matches(task, preds)]
    hits.sort(key=lambda task: task.key())
    return hits


def top_k(tasks, k):
    """Return the K highest ranked tasks, tolerant of k beyond the registry."""
    ranked = sorted(tasks, key=lambda task: task.key())
    if k <= 0:
        return []
    return ranked[:k]


def render_filter(hits):
    """Render the canonical FILTER block."""
    lines = ["FILTER count=%d" % len(hits)]
    for task in hits:
        lines.append("TASK %s pri=%d dur=%d due=%d tag=%s score=%d" % (
            task.tid, task.pri, task.dur, task.due, task.tag, task.score()))
    lines.append("END count=%d" % len(hits))
    return lines
