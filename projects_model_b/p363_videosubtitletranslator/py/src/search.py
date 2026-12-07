"""Predicate filtering, multi-key ordering and top-K selection."""
import domain as dom
import metrics
from lexer import LexError, has_only, parse_enum, parse_int, require

FILTER_KEYS = ("fmt", "status", "src", "dst", "mincues", "maxcues", "by", "k")
SORT_FIELDS = ("id", "cues", "chars", "cost", "coverage")


def _predicate(project, fields):
    """Evaluate the conjunctive filter envelope for one project."""
    if "fmt" in fields and project.fmt != fields["fmt"]:
        return False
    if "status" in fields and project.status != fields["status"]:
        return False
    if "src" in fields and project.src != fields["src"]:
        return False
    if "dst" in fields and project.dst != fields["dst"]:
        return False
    if "mincues" in fields and project.cues < fields["mincues"]:
        return False
    if "maxcues" in fields and project.cues > fields["maxcues"]:
        return False
    return True


def _sort_key(project, by):
    """Descending numeric key with ascending id tie-break."""
    if by == "id":
        return (0, project.pid)
    value = getattr(project, by)
    return (-value, project.pid)


def filter_projects(registry, fields):
    """Apply filters, ordering, limit and render row lines."""
    has_only(fields, FILTER_KEYS)
    fmt = parse_enum(fields["fmt"], dom.FORMATS) if "fmt" in fields else None
    status = parse_enum(fields["status"], dom.STATUSES) if "status" in fields else None
    src = parse_enum(fields["src"], dom.LANGS) if "src" in fields else None
    dst = parse_enum(fields["dst"], dom.LANGS) if "dst" in fields else None
    by = parse_enum(fields["by"], SORT_FIELDS) if "by" in fields else "id"
    limit = parse_int(fields["k"], 1, 1000) if "k" in fields else None
    low = parse_int(fields["mincues"], 0, dom.MAX_CUES) if "mincues" in fields else None
    high = parse_int(fields["maxcues"], 0, dom.MAX_CUES) if "maxcues" in fields else None
    if low is not None and high is not None and low > high:
        raise LexError("RANGE")
    active = {}
    for key, value in (("fmt", fmt), ("status", status), ("src", src),
                       ("dst", dst), ("mincues", low), ("maxcues", high)):
        if value is not None:
            active[key] = value
    matched = [p for p in registry.all_sorted() if _predicate(p, active)]
    if by == "id":
        matched.sort(key=lambda p: p.pid)
    else:
        matched.sort(key=lambda p: (-getattr(p, by), p.pid))
    if limit is not None:
        matched = matched[:limit]
    lines = [metrics.render_row(p) for p in matched]
    lines.append("COUNT n=%d" % len(matched))
    return lines


def leaderboard(registry, fields):
    """Top-K ranking by a numeric field with stable id tie-break."""
    has_only(fields, ("k", "by"))
    require(fields, ("k", "by"))
    by = parse_enum(fields["by"], SORT_FIELDS)
    if by == "id":
        raise LexError("ARG")
    limit = parse_int(fields["k"], 1, 500)
    ranked = sorted(registry.all_sorted(),
                    key=lambda p: (-getattr(p, by), p.pid))[:limit]
    lines = ["RANK n=%d id=%s value=%d" % (pos + 1, p.pid, getattr(p, by))
             for pos, p in enumerate(ranked)]
    if not lines:
        lines = ["RANK none=1"]
    return lines
