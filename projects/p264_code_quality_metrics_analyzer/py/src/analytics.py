"""Composite metric scoring, grade bands, flags, aggregates and project reports."""
from typing import List, Tuple

GRADE_LETTERS = ("A", "B", "C", "D", "F")
GRADE_BANDS = ((8500, "A"), (7000, "B"), (5500, "C"), (4000, "D"))


def clamp(value: int, ceiling: int) -> int:
    return value if value < ceiling else ceiling


def complexity_points(cx: int) -> int:
    return 10000 - clamp(cx * 100, 10000)


def duplication_points(dup: int) -> int:
    return 10000 - clamp(dup, 10000)


def coverage_points(cov: int) -> int:
    return clamp(cov, 10000)


def style_points(style: int) -> int:
    return 10000 - clamp(style * 250, 10000)


def calc_score(item) -> int:
    total = complexity_points(item.cx) + duplication_points(item.dup)
    total += coverage_points(item.cov) + style_points(item.style)
    return total // 4


def grade_of(score: int) -> str:
    for threshold, letter in GRADE_BANDS:
        if score >= threshold:
            return letter
    return "F"


def flags_of(item) -> List[str]:
    flags = []
    if item.cx > 20:
        flags.append("COMPLEXITY_HIGH")
    if item.dup > 3000:
        flags.append("DUP_HIGH")
    if item.cov < 6000:
        flags.append("COVERAGE_LOW")
    if item.style > 12:
        flags.append("STYLE_DEBT")
    return sorted(flags)


def flags_text(item) -> str:
    flags = flags_of(item)
    if not flags:
        return "NONE"
    return ",".join(flags)


def metric_value(item, field: str) -> int:
    if field == "score":
        return calc_score(item)
    return item.value_of(field)


def summarize(items: List, field: str) -> Tuple[int, int, int, int, int, int]:
    if not items:
        return (0, 0, 0, 0, 0, 0)
    values = sorted(metric_value(item, field) for item in items)
    count = len(values)
    total = sum(values)
    mean = total // count
    middle = count // 2
    if count % 2 == 0:
        median = (values[middle - 1] + values[middle]) // 2
    else:
        median = values[middle]
    return (count, total, mean, median, values[0], values[-1])


def format_stats(field: str, items: List) -> str:
    count, total, mean, median, low, high = summarize(items, field)
    return "STATS %s count=%d sum=%d mean=%d median=%d min=%d max=%d" % (
        field, count, total, mean, median, low, high)


def format_report(items: List) -> str:
    if not items:
        return "REPORT count=0 mean_score=0 gradeA=0 gradeB=0 gradeC=0 gradeD=0 gradeF=0 worst=NONE best=NONE"
    count = len(items)
    total = sum(calc_score(item) for item in items)
    mean = total // count
    tally = {letter: 0 for letter in GRADE_LETTERS}
    for item in items:
        tally[grade_of(calc_score(item))] += 1
    ordered = sorted(items, key=lambda entry: (-calc_score(entry), entry.cx, entry.ident))
    best = ordered[0].ident
    worst = ordered[-1].ident
    return (
        "REPORT count=%d mean_score=%d gradeA=%d gradeB=%d gradeC=%d gradeD=%d gradeF=%d worst=%s best=%s"
        % (count, mean, tally["A"], tally["B"], tally["C"], tally["D"], tally["F"], worst, best)
    )
