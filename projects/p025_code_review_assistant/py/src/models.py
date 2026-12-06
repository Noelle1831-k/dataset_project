"""Data structures and fixed-point score helpers for the code review assistant."""

LONG_LINE_LIMIT = 60
MAX_TEXT_LEN = 4000
DEEP_NEST_LIMIT = 4
ID_CEILING = 1000000000
GROUP_LIMIT = 512

FORBIDDEN = {
    "py": ("eval", "goto"),
    "js": ("eval", "debugger"),
    "cpp": ("goto", "using_namespace"),
    "c": ("goto", "strcpy"),
}

# Grade thresholds in thousandths of a score point.
GRADES = (
    (90000, "A"),
    (75000, "B"),
    (60000, "C"),
    (40000, "D"),
)


def grade_for(millis):
    for limit, letter in GRADES:
        if millis >= limit:
            return letter
    return "F"


def to_millis(total):
    """Penalty budget: five points per severity point, clamped at zero."""
    score = 100000 - total * 5000
    if score < 0:
        return 0
    return score


def fmt2(millis):
    """Render millis as the fixed point score 'x.yz'; halves round up."""
    val = millis if millis >= 0 else -millis
    cents = val // 10
    spare = val - cents * 10
    if spare > 5 or (spare == 5 and cents % 2 == 1):
        cents += 1
    sign = "-" if millis < 0 and cents > 0 else ""
    return f"{sign}{cents // 100}.{cents % 100:02d}"


def avg_millis(total, count):
    """Truncated integer-millis average; fmt2 rounds the hundredths digit."""
    if count <= 0:
        return 0
    return total // count


class Violation:
    __slots__ = ("rule", "line", "detail", "sev")

    def __init__(self, rule, line, detail, sev):
        self.rule = rule
        self.line = line
        self.detail = detail
        self.sev = sev

    def key(self):
        return (self.line, self.rule, self.detail)

    def render(self):
        return f"  {self.rule} line={self.line} {self.detail}"


class Report:
    __slots__ = ("violations", "lines", "total", "millis", "grade")

    def __init__(self, violations, lines):
        self.violations = violations
        self.lines = lines
        total = 0
        for v in violations:
            total += v.sev
        self.total = total
        self.millis = to_millis(total)
        self.grade = grade_for(self.millis)


class HistoryPoint:
    __slots__ = ("rev", "chars", "millis")

    def __init__(self, rev, chars, millis):
        self.rev = rev
        self.chars = chars
        self.millis = millis

    def copy(self):
        return HistoryPoint(self.rev, self.chars, self.millis)


class Entry:
    __slots__ = ("id", "text", "rev", "history", "report")

    def __init__(self, eid, text, report):
        self.id = eid
        self.text = text
        self.rev = 1
        self.history = [HistoryPoint(1, len(text), report.millis)]
        self.report = report

    def touch(self, text, report):
        self.text = text
        self.rev += 1
        self.history.append(HistoryPoint(self.rev, len(text), report.millis))
        self.report = report

    def copy(self):
        clone = Entry(self.id, self.text, self.report)
        clone.rev = self.rev
        clone.history = [p.copy() for p in self.history]
        return clone


class HistoryRecord:
    __slots__ = ("op", "id", "before")

    def __init__(self, op, eid, before):
        self.op = op
        self.id = eid
        self.before = before
