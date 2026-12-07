"""Domain entities, status vocabulary and invariant checks."""

import lexer

PRIORITY_MIN = 1
PRIORITY_MAX = 5
DURATION_MAX = 60000
JOURNAL_LIMIT = 64
PRIORITY_WEIGHTS = {1: 10000, 2: 8000, 3: 6000, 4: 4000, 5: 2000}
STATUS_WORDS = ("PENDING", "PASS", "FAIL", "SKIP", "BLOCK")
STATUS_FACTORS = {"PENDING": 0, "PASS": 100, "FAIL": 0, "SKIP": 50, "BLOCK": 25}
FILTER_KEYS = ("suite", "status", "priority", "min_duration", "max_duration")


class TestCase:
    """A single tracked test case with a stable score."""

    __slots__ = ("case_id", "suite", "priority", "status", "duration_ms", "attempts")

    def __init__(self, case_id, suite, priority, duration_ms, status="PENDING", attempts=0):
        self.case_id = case_id
        self.suite = suite
        self.priority = priority
        self.duration_ms = duration_ms
        self.status = status
        self.attempts = attempts

    def score(self):
        """Return the priority/status weighted score in basis points."""
        return PRIORITY_WEIGHTS[self.priority] * STATUS_FACTORS[self.status] // 100

    def record(self):
        """Return the immutable tuple used for snapshots and rollback."""
        return (self.case_id, self.suite, self.priority, self.duration_ms,
                self.status, self.attempts)


def build_case(case_id, suite, priority_token, duration_token):
    """Validate raw tokens and build a fresh PENDING test case."""
    if not lexer.is_name(case_id) or not lexer.is_name(suite):
        raise lexer.LexError("ARG")
    priority = lexer.decode_int(priority_token, PRIORITY_MIN, PRIORITY_MAX)
    duration = lexer.decode_int(duration_token, 0, DURATION_MAX)
    return TestCase(case_id, suite, priority, duration)


def restore_case(record):
    """Rebuild a test case from a stored snapshot record."""
    return TestCase(record[0], record[1], record[2], record[3], record[4], record[5])


def decode_status(token):
    """Decode one execution status keyword."""
    return lexer.decode_choice(token, STATUS_WORDS)


def priority_band(priority):
    """Render the compact priority label used in listings."""
    return "p=%d" % priority


def is_priority(value):
    """Check that a decoded priority sits inside the supported band."""
    return PRIORITY_MIN <= value <= PRIORITY_MAX
