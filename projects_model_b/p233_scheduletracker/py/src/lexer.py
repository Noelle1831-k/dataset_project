"""Token decoding and syntax validation for the ScheduleTracker protocol."""

import re

_INT_RE = re.compile(r"^-?[0-9]+$")
_NAME_RE = re.compile(r"^[A-Za-z0-9_-]{1,32}$")

ID_MIN = 1
ID_MAX = 999999
DAY_MINUTES = 1440
START_MIN = 0
START_MAX = 1439
DURATION_MIN = 1
DURATION_MAX = 600
PRIORITY_MIN = 1
PRIORITY_MAX = 5
ROLLBACK_MAX = 100000
LIMIT_MAX = 100000


def split_line(line):
    """Split one protocol line into whitespace-delimited tokens."""
    return line.strip().split()


def parse_int(text):
    """Return a strict base-10 integer, or None when the token is malformed."""
    if not isinstance(text, str) or _INT_RE.fullmatch(text) is None:
        return None
    try:
        return int(text, 10)
    except ValueError:
        return None


def valid_id(value):
    """Check the positive entity-id bounds."""
    return value is not None and ID_MIN <= value <= ID_MAX


def valid_name(text):
    """Check the compact schedule label grammar."""
    return isinstance(text, str) and _NAME_RE.fullmatch(text) is not None


def valid_start(value):
    """Check a minute-of-day start."""
    return value is not None and START_MIN <= value <= START_MAX


def valid_duration(value):
    """Check a positive slot length."""
    return value is not None and DURATION_MIN <= value <= DURATION_MAX


def valid_priority(value):
    """Check the five-level urgency scale."""
    return value is not None and PRIORITY_MIN <= value <= PRIORITY_MAX


def valid_window(start, end):
    """Check a non-empty half-open filter window."""
    return (valid_start(start) and start is not None and end is not None
            and START_MIN <= start < end <= DAY_MINUTES)


def valid_steps(value):
    """Check a non-negative rollback depth."""
    return value is not None and 0 <= value <= ROLLBACK_MAX


def valid_limit(value):
    """Check a non-negative leaderboard limit."""
    return value is not None and 0 <= value <= LIMIT_MAX
